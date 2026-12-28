/*
 * MIT License
 *
 * Copyright (c) 2026 roleo
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

/**
 * @file aac.c
 * @brief AAC encoder in software: vo-aacenc (VisualOn, Apache 2.0, src/avd_libvoaac).
 *
 * In place of the AENC of the Allwinner MPP, whose libaacenc is a FAAC (LGPL and ISO
 * code) without sources.
 */

#include <string.h>

#include <voAAC.h>
#include <cmnMemory.h>

#include "aac.h"

/** @brief Bitrate (bit/s). */
#define AAC_BITRATE     32000

/** @brief vo-aacenc API and handle. */
static VO_AUDIO_CODECAPI aac_api;
static VO_HANDLE aac_handle;
static VO_MEM_OPERATOR aac_mem;

/**
 * @brief Open the AAC encoder: AAC-LC, 16 kHz mono, #AAC_BITRATE, ADTS header.
 * @return 0, or -1
 */
int aac_open(void)
{
    VO_CODEC_INIT_USERDATA ud;
    AACENC_PARAM p;

    voGetAACEncAPI(&aac_api);
    aac_mem.Alloc = cmnMemAlloc;
    aac_mem.Copy = cmnMemCopy;
    aac_mem.Free = cmnMemFree;
    aac_mem.Set = cmnMemSet;
    aac_mem.Check = cmnMemCheck;
    ud.memflag = VO_IMF_USERMEMOPERATOR;
    ud.memData = &aac_mem;
    if (aac_api.Init(&aac_handle, VO_AUDIO_CodingAAC, &ud) != VO_ERR_NONE) return -1;
    memset(&p, 0, sizeof(p));
    p.sampleRate = 16000;
    p.bitRate = AAC_BITRATE;
    p.nChannels = 1;
    p.adtsUsed = 1;
    if (aac_api.SetParam(aac_handle, VO_PID_AAC_ENCPARAM, &p) != VO_ERR_NONE) {
        aac_api.Uninit(aac_handle);
        aac_handle = NULL;
        return -1;
    }
    return 0;
}

/**
 * @brief Encode #AAC_SAMPLES samples.
 * @param x   samples
 * @param out receives the ADTS frame
 * @param max size of out
 * @return length of the frame, 0 if none
 */
int aac_encode(const int16_t *x, uint8_t *out, int max)
{
    VO_CODECBUFFER in = { 0 }, o = { 0 };
    VO_AUDIO_OUTPUTINFO info;

    memset(&info, 0, sizeof(info));

    in.Buffer = (uint8_t *) x;
    in.Length = AAC_SAMPLES * sizeof(int16_t);
    aac_api.SetInputData(aac_handle, &in);
    o.Buffer = out;
    o.Length = max;
    if (aac_api.GetOutputData(aac_handle, &o, &info) != VO_ERR_NONE) return 0;
    return (int) o.Length;
}

/** @brief Close the AAC encoder. */
void aac_close(void)
{
    if (aac_handle) aac_api.Uninit(aac_handle);
    aac_handle = NULL;
}

/* ------------------------------------------------------------------------ */
/* The AENC of the MPP (libcedarx_aencoder) is linked but not used: these take the
   place of libaacenc (FAAC) and libmp3enc (LAME), so that they are not in avd */

struct __AudioENC_AC320;

/** @brief No AAC encoder in the MPP. */
struct __AudioENC_AC320 *AudioAACENCEncInit(void) { return NULL; }
/** @brief See AudioAACENCEncInit(). */
int AudioAACENCEncExit(struct __AudioENC_AC320 *p) { (void) p; return 0; }
/** @brief No MP3 encoder in the MPP. */
struct __AudioENC_AC320 *AudioMP3ENCEncInit(void) { return NULL; }
/** @brief See AudioMP3ENCEncInit(). */
int AudioMP3ENCEncExit(struct __AudioENC_AC320 *p) { (void) p; return 0; }
