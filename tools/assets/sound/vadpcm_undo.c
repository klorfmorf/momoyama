/**
 * Turn ADPCM back into samples from which vadpcm_enc of the SDK makes the same ADPCM again.
 *
 *     vadpcm_undo codebook < frames > samples
 *
 * The decoded samples do nearly always. For the other frames the encoder would take another predictor or scale, because
 * it chooses those before it rounds, and the rounding is what the decoded samples have lost. The original samples are
 * less than a rounding away from the decoded ones, so this looks there for some that give the same choice.
 *
 * Compiled with vencode.c of the SDK, so that the encoder itself has the last word. The samples are big-endian.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vadpcm.h"

#define FRAME       16
#define FRAME_BYTES 9
#define HALF        8
#define ORDER       2
#define TRIES       4000000

typedef struct {
    int predictor;
    int scale;
    int values[FRAME];
    s32 decoded[FRAME];
    int low[FRAME];
    int high[FRAME];
} Frame;

static s32 ***s_table;
static s32 s_order;
static s32 s_predictors;
static u32 s_random;

/* Always the same numbers, so that a split gives the same files each time. */
static u32 random_below(u32 count)
{
    s_random ^= s_random << 13;
    s_random ^= s_random >> 17;
    s_random ^= s_random << 5;
    return s_random % count;
}

static int clip16(int value)
{
    return value > 0x7FFF ? 0x7FFF : value < -0x8000 ? -0x8000 : value;
}

static void read_frame(const u8 *bytes, const s32 *state, Frame *frame)
{
    s32 vector[ORDER + HALF];
    int step;
    int i;

    frame->scale = bytes[0] >> 4;
    frame->predictor = bytes[0] & 15;
    step = 1 << frame->scale;

    for (i = 0; i < FRAME; i++) {
        int value = i % 2 ? bytes[1 + i / 2] & 15 : bytes[1 + i / 2] >> 4;
        const s32 *before = i < HALF ? state + FRAME - ORDER : frame->decoded + HALF - ORDER;

        if (i % HALF == 0) {
            memcpy(vector, before, ORDER * sizeof(s32));
        }

        value = value > 7 ? value - 16 : value;
        frame->values[i] = value;
        vector[ORDER + i % HALF] = value * step;
        frame->decoded[i] =
            value * step
            + inner_product(ORDER + i % HALF, s_table[frame->predictor][i % HALF], vector);

        /* What rounds to this value. The encoder also puts up with one that is a single step out of range. */
        frame->low[i] = clip16(frame->decoded[i] - step / 2 - (value == -8 ? step : 0));
        frame->high[i] = clip16(frame->decoded[i] + step / 2 + (value == 7 ? step : 0));
    }
}

static int encodes_to(const u8 *bytes, const s16 *samples, const s32 *state)
{
    static u8 result[FRAME_BYTES + 1]; /* fmemopen wants to put a zero behind it */
    static FILE *file;
    s16 in[FRAME];
    s32 new_state[FRAME];

    if (file == NULL) {
        file = fmemopen(result, sizeof(result), "wb");
        if (file == NULL) {
            perror("vadpcm_undo");
            exit(1);
        }
    }

    rewind(file);
    memcpy(in, samples, sizeof(in));
    memcpy(new_state, state, sizeof(new_state));
    vencodeframe(file, in, new_state, s_table, s_order, s_predictors, FRAME);
    fflush(file);
    return memcmp(result, bytes, FRAME_BYTES) == 0;
}

/* Return how far the samples are from the right predictor and scale, by the rules of vencodeframe: 0 if they fit. */
static double distance(const Frame *frame, const s16 *samples, const s32 *state)
{
    double wanted = 0.0;
    double other = 1e30;
    double result = 0.0;
    int biggest = 0;
    int scale;
    int k;
    int i;

    for (k = 0; k < s_predictors; k++) {
        s32 vector[ORDER + HALF];
        double sum = 0.0;

        for (i = 0; i < FRAME; i++) {
            int error;

            if (i % HALF == 0) {
                vector[0] = i == 0 ? state[FRAME - 2] : samples[HALF - 2];
                vector[1] = i == 0 ? state[FRAME - 1] : samples[HALF - 1];
            }

            error = samples[i] - inner_product(ORDER + i % HALF, s_table[k][i % HALF], vector);
            vector[ORDER + i % HALF] = error;
            sum += (double)error * error;

            if (k == frame->predictor && abs(clip16(error)) > abs(biggest)) {
                biggest = clip16(error);
            }
        }

        if (k == frame->predictor) {
            wanted = sum;
        } else if (sum < other) {
            other = sum;
        }
    }

    if (wanted >= other) {
        result += (wanted - other) / (other + 1.0) + 1e-9;
    }

    for (scale = 0, i = biggest; scale < 12 && (i > 7 || i < -8); scale++) {
        i /= 2;
    }
    if (scale != frame->scale) {
        double edge = (scale < frame->scale ? 4.0 : 8.0) * (1 << frame->scale);

        result += abs(abs(biggest) - (int)edge) / edge + 1e-9;
    }
    return result;
}

static int find_samples(const u8 *bytes, const Frame *frame, const s32 *state, s16 *samples)
{
    double best;
    int i;

    for (i = 0; i < FRAME; i++) {
        samples[i] = clip16(frame->decoded[i]);
    }
    if (encodes_to(bytes, samples, state)) {
        return 1;
    }

    best = distance(frame, samples, state);
    for (i = 0; i < TRIES; i++) {
        s16 next[FRAME];
        double now;
        int count = 1 + random_below(3);

        memcpy(next, samples, sizeof(next));
        while (count-- > 0) {
            int place = random_below(FRAME);
            int room = frame->high[place] - frame->low[place];

            if (random_below(2)) {
                next[place] = frame->low[place] + random_below(room + 1);
            } else {
                int moved = next[place] + (int)random_below(room / 4 + 3) - (room / 4 + 2) / 2;

                next[place] = moved < frame->low[place]  ? frame->low[place]
                            : moved > frame->high[place] ? frame->high[place]
                                                         : moved;
            }
        }

        /* A step that is not worse is taken; now and then another one, to get out of a dead end. */
        now = distance(frame, next, state);
        if (now <= best || random_below(500) == 0) {
            best = now;
            memcpy(samples, next, sizeof(next));
            if (encodes_to(bytes, samples, state)) {
                return 1;
            }
        }
    }
    return 0;
}

int main(int argc, char **argv)
{
    s32 state[FRAME] = { 0 };
    u8 bytes[FRAME_BYTES];
    int number;
    FILE *file;

    if (argc != 2) {
        fprintf(stderr, "usage: %s codebook < frames > samples\n", argv[0]);
        return 1;
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror(argv[1]);
        return 1;
    }
    readcodebook(file, &s_table, &s_order, &s_predictors);
    fclose(file);
    if (s_order != ORDER) {
        fprintf(stderr, "%s: the order has to be %d\n", argv[1], ORDER);
        return 1;
    }

    for (number = 0; fread(bytes, FRAME_BYTES, 1, stdin) == 1; number++) {
        Frame frame;
        s16 samples[FRAME];
        int i;

        s_random = number + 1;
        if ((bytes[0] & 15) >= s_predictors) {
            fprintf(stderr, "frame %d: there is no predictor %d\n", number, bytes[0] & 15);
            return 1;
        }
        read_frame(bytes, state, &frame);
        if (!find_samples(bytes, &frame, state, samples)) {
            fprintf(stderr, "frame %d: found no samples that vadpcm_enc makes this from\n", number);
            return 1;
        }

        for (i = 0; i < FRAME; i++) {
            putchar(samples[i] >> 8 & 0xFF);
            putchar(samples[i] & 0xFF);
        }
        memcpy(state, frame.decoded, sizeof(state));
    }
    return 0;
}
