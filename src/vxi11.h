/*************************************************************************\
* Copyright (c) 2025, Michael Davidsaver
* SPDX-License-Identifier: BSD-3
* See COPYRIGHT and LICENSE files
\*************************************************************************/

#ifndef VXI11_H
#define VXI11_H

#include <deque>
#include <vector>

#include <stdint.h>

namespace vxi11 {

enum class Flags {
    WaitLock = 0x1,
    End = 0x8,
    TermCharSet = 0x80,
};

enum class Reason {
    REQCNT = 1,
    CHR = 2,
    END = 4,
};

enum class Status {
    Ok=0,
    Syntax=1,
    DeviceNoAccess=3,
    InvalidLinkID=4,
    Param=5,
    NoChannel=6,
    OpNotSupport=8,
    NoMem=9,
    DevLocked=11,
    NotLocked=12,
    Timeout=15,
    IO=17,
    InvalidAddr=21,
    Abort=23,
    ChanAlreadyEst=29,
};

extern
struct Context {
    std::vector<uint8_t> cmd;
    std::deque<std::vector<uint8_t>> resp;
} *gblctxt;

} // namespace vxi11

#endif // VXI11_H
