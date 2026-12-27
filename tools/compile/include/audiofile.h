/*
 * Minimal replacement for libaudiofile, which is required by the SDK's tabledesign. It supports only
 * 16-bit .aiff files and avoids the need to install the library.
 *
 * afOpenFile returns NULL if the file cannot be read.
 */
#ifndef AUDIOFILE_H
#define AUDIOFILE_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AF_DEFAULT_TRACK 1001

typedef struct {
    FILE *file;
    int channels;
    int bits;
    int frames; /* Remaining frames */
} *AFfilehandle;

static uint32_t af_number(const unsigned char *bytes, int size)
{
    uint32_t number = 0;

    while (size-- > 0) {
        number = number << 8 | *bytes++;
    }
    return number;
}

/* Seek to the samples. Return 0 if no COMM chunk precedes them. */
static int af_find_samples(AFfilehandle af)
{
    unsigned char head[12];
    unsigned char common[8];

    if (fread(head, 12, 1, af->file) != 1 || memcmp(head, "FORM", 4) != 0 || memcmp(head + 8, "AIFF", 4) != 0) {
        return 0;
    }

    while (fread(head, 8, 1, af->file) == 1) {
        long size = af_number(head + 4, 4);
        long next = ftell(af->file) + size + size % 2;

        if (memcmp(head, "COMM", 4) == 0) {
            if (fread(common, 8, 1, af->file) != 1) {
                return 0;
            }
            af->channels = af_number(common, 2);
            af->frames = af_number(common + 2, 4);
            af->bits = af_number(common + 6, 2);
        } else if (memcmp(head, "SSND", 4) == 0) {
            /* Skip the data offset and block size that precede the samples. */
            return af->channels != 0 && fread(common, 8, 1, af->file) == 1
                && fseek(af->file, af_number(common, 4), SEEK_CUR) == 0;
        }

        if (fseek(af->file, next, SEEK_SET) != 0) {
            return 0;
        }
    }
    return 0;
}

static AFfilehandle afOpenFile(const char *path, const char *mode, void *setup)
{
    AFfilehandle af = calloc(1, sizeof(*af));

    (void)setup;
    if (af == NULL) {
        return NULL;
    }

    af->file = fopen(path, mode);
    if (af->file != NULL && af_find_samples(af)) {
        return af;
    }

    if (af->file != NULL) {
        fclose(af->file);
    }
    free(af);
    return NULL;
}

static int afGetChannels(AFfilehandle af, int track)
{
    (void)track;
    return af->channels;
}

static int afGetTrackIDs(AFfilehandle af, int *ids)
{
    (void)af;
    (void)ids;
    return 1;
}

static void afGetSampleFormat(AFfilehandle af, int track, int *format, int *bits)
{
    (void)track;
    *format = 0;
    *bits = af->bits;
}

static int afGetFrameCount(AFfilehandle af, int track)
{
    (void)track;
    return af->frames;
}

/* tabledesign calls this but ignores the result. */
static double afGetRate(AFfilehandle af, int track)
{
    (void)af;
    (void)track;
    return 0.0;
}

static int afReadFrames(AFfilehandle af, int track, void *samples, int count)
{
    unsigned char bytes[2];
    int done;

    (void)track;
    for (done = 0; done < count && af->frames > 0 && fread(bytes, 2, 1, af->file) == 1; done++, af->frames--) {
        ((int16_t *)samples)[done] = af_number(bytes, 2);
    }
    return done;
}

#endif /* AUDIOFILE_H */
