#pragma once

class HelloThread {
  class Impl;

 public:
  HelloThread();
  virtual ~HelloThread();

 public:
  void Start();
  void Stop();
  void Wait();

 protected:
  virtual void Run() = 0;

 private:
  Impl *impl_{nullptr};
};
