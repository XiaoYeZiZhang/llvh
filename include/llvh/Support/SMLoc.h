//===- SMLoc.h - Source location for use with diagnostics -------*- C++ -*-===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//
//
// This file declares the SMLoc class.  This class encapsulates a location in
// source code for use in diagnostics.
//
//===----------------------------------------------------------------------===//

#ifndef LLVH_SUPPORT_SMLOC_H
#define LLVH_SUPPORT_SMLOC_H

#include <cassert>

#include "llvh/ADT/None.h"

namespace llvh {

/// Represents a location in source code.
class SMLoc {
  const char *Ptr = nullptr;

 public:
  SMLoc() = default;

  bool isValid() const {
    return Ptr != nullptr;
  }

  bool operator==(const SMLoc &RHS) const {
    return RHS.Ptr == Ptr;
  }
  bool operator!=(const SMLoc &RHS) const {
    return RHS.Ptr != Ptr;
  }

  const char *getPointer() const {
    return Ptr;
  }

  static SMLoc getFromPointer(const char *Ptr) {
    SMLoc L;
    L.Ptr = Ptr;
    return L;
  }

  static SMLoc getFromPointer(const char *Ptr, int index) {
    SMLoc L;
    L.Ptr = Ptr + index;
    return L;
  }
};

/// Represents a range in source code.
///
/// SMRange is implemented using a half-open range, as is the convention in C++.
/// In the string "abc", the range [1,3) represents the substring "bc", and the
/// range [2,2) represents an empty range between the characters "b" and "c".
class SMRange {
 public:
  SMLoc Start, End;

  SMRange() = default;
  SMRange(NoneType) {}
  SMRange(SMLoc St, SMLoc En) : Start(St), End(En) {
    assert(
        Start.isValid() == End.isValid() &&
        "Start and End should either both be valid or both be invalid!");
  }

  const SMLoc &getStartLoc() const {
    return Start;
  }

  const SMLoc &getEndLoc() const {
    return End;
  }

  bool isValid() const {
    return Start.isValid();
  }
};

} // end namespace llvh

#endif // LLVM_SUPPORT_SMLOC_H
