#pragma once

namespace adlib {
struct SampleImportTap {
 int first;
 int second;
 float fraction;
};

// Precondition: a finite nonnegative position and at least two source frames.
inline SampleImportTap sampleImportTap(int frames, double position) noexcept {
 if (position >= static_cast<double>(frames - 1))
  return {frames - 2, frames - 1, 1.f};
 const int first = static_cast<int>(position);
 return {first, first + 1, static_cast<float>(position - first)};
}
}
