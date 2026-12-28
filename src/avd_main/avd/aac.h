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
 * @file aac.h
 * @brief AAC encoder in software (vo-aacenc): 16 kHz mono, ADTS.
 */

#ifndef AAC_H
#define AAC_H

#include <stdint.h>

/** @brief Samples of an AAC frame. */
#define AAC_SAMPLES     1024
/** @brief Delay of the encoder (and decoder): the audio of a frame is this older than its samples (1600 samples). */
#define AAC_DELAY_US    100000

/**
 * @brief Open the encoder.
 * @return 0, or -1
 */
int  aac_open(void);
/**
 * @brief Encode #AAC_SAMPLES samples.
 * @param x   samples
 * @param out receives the ADTS frame
 * @param max size of out
 * @return length of the frame, 0 if none
 */
int  aac_encode(const int16_t *x, uint8_t *out, int max);
/** @brief Close the encoder. */
void aac_close(void);

#endif
