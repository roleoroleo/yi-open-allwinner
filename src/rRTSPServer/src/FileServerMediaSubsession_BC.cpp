/*
 * Copyright (c) 2026 roleo.
 *
 * Based on FileServerMediaSubsession of live555 (liveMedia), modified by roleo.
 * Copyright (c) 1996-2026 Live Networks, Inc. All rights reserved.
 * live555 is released under the GNU Lesser General Public License, version 3
 * or later; this modified version under the GNU General Public License below.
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

/*
 * A ServerMediaSubsession object
 */

#include "FileServerMediaSubsession_BC.hh"

FileServerMediaSubsession_BC
::FileServerMediaSubsession_BC(UsageEnvironment& env, char const* fileName,
			    Boolean reuseFirstSource)
  : OnDemandServerMediaSubsession_BC(env, reuseFirstSource),
    fFileSize(0) {
  fFileName = strDup(fileName);
}

FileServerMediaSubsession_BC::~FileServerMediaSubsession_BC() {
  delete[] (char*)fFileName;
}
