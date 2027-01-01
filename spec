/*
 * ROM segments in the makerom format (see README.md).
 *
 * configure.py generates the included files in build/<version>/spec/ (see tools/configure/spec_lists.py). The file
 * ordering must match include/files.h.
 *
 * codesegment.o and the _obj.o files are linked from the objects listed in src/<directory>/files.txt.
 */

beginseg
    name    "main"
    flags   BOOT OBJECT
    entry   main_boot
    stack   g_boot_stack + 0x2000
    include "codesegment.o"
    include "src/sys/rsp.o"
endseg

#include "spec/sound"

beginseg
    name    "ascii"
    flags   OBJECT
    number  5
    include "tex/ascii.o"
endseg

beginseg
    name    "pakfiler_tex"
    flags   OBJECT
    number  5
    include "tex/pakfiler_tex.o"
endseg

beginseg
    name    "sprite"
    flags   OBJECT
    number  6
    include "tex/sprite.o"
endseg

beginseg
    name    "file_4"
    flags   OBJECT
    number  11
    include "src/sys/file_4.o"
endseg

beginseg
    name    "file_5"
    flags   OBJECT
    number  12
    include "src/sys/file_5.o"
endseg

beginseg
    name    "file_6"
    flags   OBJECT
    number  13
    include "src/sys/file_6.o"
endseg

beginseg
    name    "rail_data"
    flags   OBJECT
    number  0
    include "src/douchu/rail_data.o"
endseg

beginseg
    name    "frame_buffers"
    flags   OBJECT
    address 0x80261000
    include "src/sys/frame_buffers.o"
endseg

beginseg
    name    "amem_heap"
    flags   OBJECT
    address 0x802F7000
    include "src/sys/amem_heap.o"
endseg

beginseg
    name    "wave_uty_buffer"
    flags   OBJECT
    address 0x80304000
    include "src/sys/wave_uty_buffer.o"
endseg

beginseg
    name    "douchu_obj"
    flags   OBJECT
    after   "main"
    include "douchu_obj.o"
endseg

beginseg
    name    "enemy_obj"
    flags   OBJECT
    after   "douchu_obj"
    include "enemy_obj.o"
endseg

beginseg
    name    "boss3d_obj"
    flags   OBJECT
    after   "main"
    include "boss3d_obj.o"
endseg

beginseg
    name    "bomber_obj"
    flags   OBJECT
    after   "main"
    include "bomber_obj.o"
endseg

beginseg
    name    "diary_obj"
    flags   OBJECT
    after   "main"
    include "diary_obj.o"
endseg

beginseg
    name    "gameover_obj"
    flags   OBJECT
    after   "main"
    include "src/gameover/gameover.o"
endseg

beginseg
    name    "pause_obj"
    flags   OBJECT
    after   "douchu_obj"
    include "pause_obj.o"
endseg

beginseg
    name    "opening_obj"
    flags   OBJECT
    after   "douchu_obj"
    include "opening_obj.o"
endseg

beginseg
    name    "title_obj"
    flags   OBJECT
    after   "douchu_obj"
    include "src/title/title.o"
endseg

beginseg
    name    "glogo_obj"
    flags   OBJECT
    after   "main"
    include "src/glogo/glogo.o"
endseg

beginseg
    name    "showtitle_obj"
    flags   OBJECT
    after   "douchu_obj"
    include "showtitle_obj.o"
endseg

beginseg
    name    "konami_obj"
    flags   OBJECT
    after   "main"
    include "src/konami/konami.o"
endseg

beginseg
    name    "pakfiler_obj"
    flags   OBJECT
    after   "main"
    include "src/pakfiler/pakfiler.o"
endseg

#include "spec/assets"

beginseg
    name    "ENDSIZE"
    flags   OBJECT
    number  0
    include "src/sys/endsize.o"
endseg

beginwave
    name    "mnsg"
    include "main"
#include "spec/sound_wave"
    include "ascii"
    include "pakfiler_tex"
    include "sprite"
    include "file_4"
    include "file_5"
    include "file_6"
    include "rail_data"
    include "frame_buffers"
    include "amem_heap"
    include "wave_uty_buffer"
    include "douchu_obj"
    include "enemy_obj"
    include "boss3d_obj"
    include "bomber_obj"
    include "diary_obj"
    include "gameover_obj"
    include "pause_obj"
    include "opening_obj"
    include "title_obj"
    include "glogo_obj"
    include "showtitle_obj"
    include "konami_obj"
    include "pakfiler_obj"
#include "spec/assets_wave"
    include "ENDSIZE"
endwave
