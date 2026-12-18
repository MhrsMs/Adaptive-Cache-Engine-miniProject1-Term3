#pragma once
enum class Mode { FIFO, LRU, Adaptive };
inline const char *name(Mode m) {
  return m == Mode::FIFO ? "FIFO" : m == Mode::LRU ? "LRU" : "ADAPTIVE";
}