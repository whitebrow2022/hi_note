#pragma once

template <class T>
inline T MyMin(T a, T b) {
  return a < b ? a : b;
}
template <class T>
inline T MyMax(T a, T b) {
  return a > b ? a : b;
}

template <class T>
inline int MyCompare(T a, T b) {
  return a == b ? 0 : (a < b ? -1 : 1);
}

inline int BoolToInt(bool v) { return (v ? 1 : 0); }
inline unsigned BoolToUInt(bool v) { return (v ? 1u : 0u); }
inline bool IntToBool(int v) { return (v != 0); }
