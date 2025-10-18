#pragma once

#include "x_plat_lib_name_qt_common/x_plat_lib_name_qt_common_export.h"

// std headers
#include <functional>

// qt headers
#include <QIODevice>
#include <QObject>
#include <QSharedData>
#include <QStringList>

#ifdef Q_OS_WIN
typedef struct _PROCESS_INFORMATION *Q_PID;
#else
typedef qint64 Q_PID;
#endif
#if defined(Q_OS_WIN) || defined(Q_CLANG_QDOC)
typedef struct _SECURITY_ATTRIBUTES Q_SECURITY_ATTRIBUTES;
typedef struct _STARTUPINFOW Q_STARTUPINFO;
#endif

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

class QProcessPrivate;
class QProcessEnvironmentPrivate;

class X_PLAT_LIB_NAME_QT_COMMON_API QProcessEnvironment {
 public:
  QProcessEnvironment();
  QProcessEnvironment(const QProcessEnvironment &other);
  ~QProcessEnvironment();
  QProcessEnvironment &operator=(QProcessEnvironment &&other) noexcept {
    swap(other);
    return *this;
  }
  QProcessEnvironment &operator=(const QProcessEnvironment &other);

  void swap(QProcessEnvironment &other) noexcept { qSwap(d, other.d); }

  bool operator==(const QProcessEnvironment &other) const;
  inline bool operator!=(const QProcessEnvironment &other) const { return !(*this == other); }

  bool isEmpty() const;
  void clear();

  bool contains(const QString &name) const;
  void insert(const QString &name, const QString &value);
  void remove(const QString &name);
  QString value(const QString &name, const QString &defaultValue = QString()) const;

  QStringList toStringList() const;

  QStringList keys() const;

  void insert(const QProcessEnvironment &e);

  static QProcessEnvironment systemEnvironment();

 private:
  friend class QProcessPrivate;
  friend class QProcessEnvironmentPrivate;
  QSharedDataPointer<QProcessEnvironmentPrivate> d;
};

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

Q_DECLARE_SHARED(X_PLAT_LIB_NAME_QT_COMMON::QProcessEnvironment)

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

class X_PLAT_LIB_NAME_QT_COMMON_API QProcess : public QIODevice {
  Q_OBJECT
 public:
  enum ProcessError {
    FailedToStart,  // ### file not found, resource error
    Crashed,
    Timedout,
    ReadError,
    WriteError,
    UnknownError
  };
  Q_ENUM(ProcessError)

  enum ProcessState { NotRunning, Starting, Running };
  Q_ENUM(ProcessState)

  enum ProcessChannel { StandardOutput, StandardError };
  Q_ENUM(ProcessChannel)

  enum ProcessChannelMode {
    SeparateChannels,
    MergedChannels,
    ForwardedChannels,
    ForwardedOutputChannel,
    ForwardedErrorChannel
  };
  Q_ENUM(ProcessChannelMode)

  enum InputChannelMode { ManagedInputChannel, ForwardedInputChannel };
  Q_ENUM(InputChannelMode)

  enum ExitStatus { NormalExit, CrashExit };
  Q_ENUM(ExitStatus)

  explicit QProcess(QObject *parent = nullptr);
  virtual ~QProcess();

  void start(const QString &program, const QStringList &arguments, OpenMode mode = ReadWrite);
  void start(OpenMode mode = ReadWrite);
  bool startDetached(qint64 *pid = nullptr);
  bool open(OpenMode mode = ReadWrite) override;

  QString program() const;
  void setProgram(const QString &program);

  QStringList arguments() const;
  void setArguments(const QStringList &arguments);

  ProcessChannelMode processChannelMode() const;
  void setProcessChannelMode(ProcessChannelMode mode);
  InputChannelMode inputChannelMode() const;
  void setInputChannelMode(InputChannelMode mode);

  ProcessChannel readChannel() const;
  void setReadChannel(ProcessChannel channel);

  void closeReadChannel(ProcessChannel channel);
  void closeWriteChannel();

  void setStandardInputFile(const QString &fileName);
  void setStandardOutputFile(const QString &fileName, OpenMode mode = Truncate);
  void setStandardErrorFile(const QString &fileName, OpenMode mode = Truncate);
  void setStandardOutputProcess(QProcess *destination);

#if defined(Q_OS_WIN) || defined(Q_CLANG_QDOC)
  QString nativeArguments() const;
  void setNativeArguments(const QString &arguments);
  struct CreateProcessArguments {
    const wchar_t *applicationName;
    wchar_t *arguments;
    Q_SECURITY_ATTRIBUTES *processAttributes;
    Q_SECURITY_ATTRIBUTES *threadAttributes;
    bool inheritHandles;
    unsigned long flags;
    void *environment;
    const wchar_t *currentDirectory;
    Q_STARTUPINFO *startupInfo;
    Q_PID processInformation;
  };
  typedef std::function<void(CreateProcessArguments *)> CreateProcessArgumentModifier;
  CreateProcessArgumentModifier createProcessArgumentsModifier() const;
  void setCreateProcessArgumentsModifier(CreateProcessArgumentModifier modifier);
#endif  // Q_OS_WIN || Q_CLANG_QDOC

  QString workingDirectory() const;
  void setWorkingDirectory(const QString &dir);

  void setEnvironment(const QStringList &environment);
  QStringList environment() const;
  void setProcessEnvironment(const QProcessEnvironment &environment);
  QProcessEnvironment processEnvironment() const;

  QProcess::ProcessError error() const;
  QProcess::ProcessState state() const;

  qint64 processId() const;

  bool waitForStarted(int msecs = 30000);
  bool waitForReadyRead(int msecs = 30000) override;
  bool waitForBytesWritten(int msecs = 30000) override;
  bool waitForFinished(int msecs = 30000);

  QByteArray readAllStandardOutput();
  QByteArray readAllStandardError();

  int exitCode() const;
  QProcess::ExitStatus exitStatus() const;

  // QIODevice
  qint64 bytesAvailable() const override;  // ### Qt6: remove trivial override
  qint64 bytesToWrite() const override;
  bool isSequential() const override;
  bool canReadLine() const override;  // ### Qt6: remove trivial override
  void close() override;
  bool atEnd() const override;  // ### Qt6: remove trivial override

  static int execute(const QString &program, const QStringList &arguments);
  static bool startDetached(const QString &program, const QStringList &arguments,
                            const QString &workingDirectory
#if defined(Q_QDOC)
                            = QString()
#endif
                                ,
                            qint64 *pid = nullptr);
#if !defined(Q_QDOC)
  static bool startDetached(const QString &program, const QStringList &arguments);  // ### Qt6: merge overloads
#endif

  static QStringList systemEnvironment();

  static QString nullDevice();

  static QStringList splitCommand(QStringView command);

 public Q_SLOTS:
  void terminate();
  void kill();

 Q_SIGNALS:
  void started(QPrivateSignal);
  void finished(int exitCode, QProcess::ExitStatus exitStatus);
  void errorOccurred(QProcess::ProcessError error);
  void stateChanged(QProcess::ProcessState state, QPrivateSignal);

  void readyReadStandardOutput(QPrivateSignal);
  void readyReadStandardError(QPrivateSignal);

 protected:
  void setProcessState(ProcessState state);

  virtual void setupChildProcess();

  // QIODevice
  qint64 readData(char *data, qint64 maxlen) override;
  qint64 writeData(const char *data, qint64 len) override;

 private slots:
  bool canReadStandardOutput();
  bool canReadStandardError();
  bool canWrite();
  bool startupNotification();
  bool processDied();

 private:
  Q_DECLARE_PRIVATE(QProcess)
  Q_DISABLE_COPY(QProcess)
};

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
