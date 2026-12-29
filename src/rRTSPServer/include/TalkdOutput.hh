/*
 * Copyright (c) 2026 roleo.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, version 3.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/**
 * @file TalkdOutput.hh
 * @brief Output of the audio back channel: the talkd socket.
 */

#ifndef _TALKD_OUTPUT_HH
#define _TALKD_OUTPUT_HH

#include "UsageEnvironment.hh"
#include <stdio.h>

/**
 * @brief Open the output of a back channel stream to talkd.
 *
 * Connect to talkd (socket $RRTSP_TALKD_SOCKET, default /tmp/talkd.sock) and
 * announce a stream in codec at sampleRate, mono: talkd decodes and mixes it,
 * drives the speaker amplifier and knows when the stream ends (the socket
 * closes). The descriptor is non-blocking: a full buffer drops data, it never
 * blocks. SIGPIPE is ignored (talkd gone: EPIPE, handled by the sinks).
 *
 * @param env        environment (receives the error message)
 * @param codec      "aac" = ADTS, "alaw", "ulaw", "pcm" = s16le
 * @param sampleRate rate; 0: not sent (AAC has it in the ADTS headers)
 * @return the output, NULL if talkd is not running (no back channel) or on errors
 */
FILE* openSpeakerOutput(UsageEnvironment& env, char const* codec, int sampleRate);

#endif
