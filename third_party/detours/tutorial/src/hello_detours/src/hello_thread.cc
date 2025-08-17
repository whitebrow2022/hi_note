#include "hello_thread.h"

//
#include <Windows.h>

//
#include "spdlog_wrapper/log/logger.h"

class HelloThread::Impl {
 public:
  static DWORD WINAPI HelloThreadProc(LPVOID lpparam) {
    HelloThread* thread_inst = reinterpret_cast<HelloThread*>(lpparam);
    do {
      if (!thread_inst) {
        break;
      }

      thread_inst->Run();
    } while (false);

    if (thread_inst) {
      thread_inst->impl_->SetRunning(true);
    }

    return 0;
  }

 public:
  void SetRunning(bool running) {
    if (running) {
      InterlockedExchange(&running_flag_, 1);
    } else {
      InterlockedExchange(&running_flag_, 0);
    }
  }
  bool IsRunning() const {
    LONG old_flag = InterlockedExchange(&running_flag_, running_flag_);
    if (old_flag == 0) {
      return false;
    }
    return true;
  }

  mutable volatile LONG running_flag_{0};
  DWORD thread_id_{0};
  HANDLE thread_handle_{nullptr};
};

HelloThread::HelloThread() : impl_(new Impl()) {}
HelloThread::~HelloThread() {
  if (impl_->thread_handle_) {
    ::CloseHandle(impl_->thread_handle_);
    impl_->thread_handle_ = nullptr;
  }
}

void HelloThread::Start() {
  if (impl_->IsRunning()) {
    return;
  }

  impl_->SetRunning(true);

  DWORD thread_id = 0;
  impl_->thread_handle_ = CreateThread(nullptr, 0, HelloThread::Impl::HelloThreadProc, this, 0, &thread_id);
  if (impl_->thread_handle_ == nullptr) {
    LOG_ERROR() << "CreateThread failed: " << GetLastError();
    impl_->SetRunning(false);
  }
  impl_->thread_id_ = thread_id;
}
void HelloThread::Stop() {
  if (!impl_->IsRunning()) {
    return;
  }
}
void HelloThread::Wait() {
  if (!impl_->IsRunning()) {
    return;
  }
  if (!impl_->thread_handle_) {
    return;
  }
  DWORD ret = ::WaitForSingleObject(impl_->thread_handle_, INFINITE);
  if (ret == WAIT_OBJECT_0) {
  }
}
