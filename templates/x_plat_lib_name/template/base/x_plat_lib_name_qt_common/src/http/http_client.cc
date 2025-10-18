#include "x_plat_lib_name_qt_common/http/http_client.h"

// stl headers
#include <memory>
#include <string>
#include <unordered_map>

// qt headers
#include <QByteArray>
#include <QDataStream>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QHostInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QSharedPointer>
#include <QUrl>
#include <QUrlQuery>

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

class HttpClientImplementation {
 public:
  QScopedPointer<QNetworkAccessManager> m_pNetworkManager;
  std::unordered_map<std::string, std::string> m_mapGlobalHeaders;
  std::string m_baseUri;

  explicit HttpClientImplementation(const std::string& baseUri)
      : m_pNetworkManager(new QNetworkAccessManager()), m_baseUri(baseUri) {
    if (!m_baseUri.empty() && m_baseUri.back() == '/') {
      m_baseUri.pop_back();
    }
  }

  ~HttpClientImplementation() {
    if (m_pNetworkManager) m_pNetworkManager.reset();
  }

  void addHeader(const std::string& key, const std::string& val) {
    if (key.empty() || val.empty()) {
      return;
    }

    auto v = val;
    if (m_mapGlobalHeaders.count(key)) {
      v = m_mapGlobalHeaders[key] + "," + val;
    }

    m_mapGlobalHeaders[key] = v;
  }

  void removeHeader(const std::string& key) {
    //
    m_mapGlobalHeaders.erase(key);
  }

  void clearHeader() {
    //
    m_mapGlobalHeaders.clear();
  }

  void processUrl(QNetworkRequest* req, const std::string& path, const HttpQueries& queries) {
    if (!req) {
      return;
    }
    // process url host and path
    QUrl url(path.c_str());
    if (!url.isValid() || url.host().isEmpty()) {
      url = m_baseUri.c_str();

      if (*path.begin() != '/') {
        url.setPath(url.path() + "/" + path.c_str());
      } else {
        url.setPath(url.path() + path.c_str());
      }
    }

    // process url queries
    QUrlQuery qs(url.query());
    for (auto q : queries) {
      QJsonParseError json_err;
      QJsonDocument json_doc = QJsonDocument::fromJson(q.second.c_str(), &json_err);
      if (json_doc.isArray()) {
        QJsonArray json_arr = json_doc.array();
        QString item_key = QString::fromStdString(q.first) + "[]";
        for (const QJsonValue& value : json_arr) {
          QString str_value = value.toString();
          qs.addQueryItem(item_key, value.toString());
        }
        continue;
      }
      qs.addQueryItem(q.first.c_str(), q.second.c_str());
    }
    url.setQuery(qs);

    // set url
    req->setUrl(url);
  }

  void processHeaders(QNetworkRequest* req, const HttpHeaders& headers) {
    if (!req) {
      return;
    }
    // add global headers
    for (auto kv : m_mapGlobalHeaders) {
      req->setRawHeader(                                                   //
          QByteArray(kv.first.data(), static_cast<int>(kv.first.size())),  //
          QByteArray(kv.second.data(), static_cast<int>(kv.second.size())));
    }

    // add per instance headers
    for (auto kv : headers) {
      req->setRawHeader(                                                   //
          QByteArray(kv.first.data(), static_cast<int>(kv.first.size())),  //
          QByteArray(kv.second.data(), static_cast<int>(kv.second.size())));
    }
  }

  QNetworkRequest buildRequest(const std::string& path, const HttpQueries& queries, const HttpHeaders& headers) {
    QNetworkRequest req;
    processUrl(&req, path, queries);
    processHeaders(&req, headers);
    return req;
  }

  using ResponseCompleteHandler = std::function<void(QNetworkReply*)>;

  void send(const std::string& path, const HttpMethod& method, const char* content, const size_t length,
            const std::string& content_type, ResponseCompleteHandler complete_handler,
            const HttpQueries& queries = HttpQueries(), const HttpHeaders& headers = HttpHeaders(),
            int timeoutMs = HttpClient::kDefaultTimeOutMS) {
    QNetworkReply* response = nullptr;

    // build request
    auto request = buildRequest(path, queries, headers);
    request.setTransferTimeout(timeoutMs);

    // perform request
    if (HttpMethod::eHead == method) {
      response = m_pNetworkManager->head(request);
    } else if (HttpMethod::eGet == method) {
      response = m_pNetworkManager->get(request);
    } else if (HttpMethod::ePost == method) {
      // set content type
      request.setHeader(QNetworkRequest::ContentTypeHeader, content_type.c_str());

      // build content byte array
      QByteArray data(content, static_cast<int>(length));
      response = m_pNetworkManager->post(request, data);
    } else {
      // not supported
      throw std::runtime_error("unsupported method");
    }

    // invalid response
    if (!response) {
      complete_handler(nullptr);
      return;
    }

    // connect complete signal
    response->connect(response, &QNetworkReply::finished, std::bind(complete_handler, response));
  }

  std::pair<bool, std::string> SyncSend(const std::string& path, const HttpMethod& method, const char* content,
                                        const size_t length, const std::string& content_type,
                                        const HttpQueries& queries = HttpQueries(),
                                        const HttpHeaders& headers = HttpHeaders(),
                                        int timeoutMs = HttpClient::kDefaultTimeOutMS) {
    QNetworkReply* response = nullptr;

    // build request
    auto request = buildRequest(path, queries, headers);
    std::string url_str = request.url().toString().toStdString();
    request.setTransferTimeout(timeoutMs);

    QEventLoop loop;

    QObject::connect(m_pNetworkManager.get(), &QNetworkAccessManager::finished, &loop, &QEventLoop::quit);

    // perform request
    if (HttpMethod::eHead == method) {
      response = m_pNetworkManager->head(request);
    } else if (HttpMethod::eGet == method) {
      response = m_pNetworkManager->get(request);
    } else if (HttpMethod::ePost == method) {
      // set content type
      request.setHeader(QNetworkRequest::ContentTypeHeader, content_type.c_str());

      // build content byte array
      QByteArray data(content, static_cast<int>(length));
      response = m_pNetworkManager->post(request, data);
    } else {
      // not supported
      throw std::runtime_error("unsupported method");
    }

    loop.exec();

    std::string info;
    bool ret = false;
    if (response->error() == QNetworkReply::NoError) {
      QByteArray responseData = response->readAll();
      // Assuming the server response contains the IP in the body or headers
      QString ip_address = response->rawHeader("X-Forwarded-For");  // Example header
      if (ip_address.isEmpty()) {
        ip_address = response->rawHeader("Client-IP");  // Another common header
      }
      LOG_TRACE() << "user ip address: " << ip_address.toStdString();
      QString server_addresses = response->url().host();
      LOG_TRACE() << "server host: " << server_addresses.toStdString();
      QHostInfo hostInfo = QHostInfo::fromName(response->url().host());
      QList<QHostAddress> addresses = hostInfo.addresses();
      if (!addresses.isEmpty()) {
        QStringList server_addr_list;
        for (const auto& host_addr : addresses) {
          server_addr_list.push_back(host_addr.toString());
        }
        LOG_TRACE() << "server host ip address : " << server_addr_list.join(",").toStdString();
      }
      info = responseData.toStdString();
      ret = true;
    } else {
      info = response->errorString().toStdString();
    }

    response->deleteLater();

    return {ret, info};
  }

  using DownloadProgressHandler = std::function<void(QNetworkReply*, qint64, qint64)>;

  void download(const std::string& url,                    //
                ResponseCompleteHandler complete_handler,  //
                DownloadProgressHandler progress_handler   //
  ) {
    // build request
    QNetworkRequest request;
    request.setUrl(QUrl(url.c_str()));

    // perform request
    QNetworkReply* response = m_pNetworkManager->get(request);

    // invalid response
    if (!response) {
      complete_handler(nullptr);
      return;
    }

    // connect signals
    response->connect(response, &QNetworkReply::finished, std::bind(complete_handler, response));
    response->connect(response, &QNetworkReply::downloadProgress,
                      std::bind(progress_handler, response, std::placeholders::_1, std::placeholders::_2));
  }
};

#define CONTENT_TYPE_APPLICATION_JSON "application/json"
#define CONTENT_TYPE_UTF8_PLAIN_TEXT "text/plain; charset=utf-8"

HttpClient::HttpClient(const std::string& baseUri) : m_pImpl(new HttpClientImplementation(baseUri)) {}

HttpClient::HttpClient() : HttpClient("") {}

HttpClient::~HttpClient() {
  if (m_pImpl) {
    delete m_pImpl;
  }
}

void HttpClient::AddHeader(const std::string& key, const std::string& val) {
  if (key.empty() || val.empty()) {
    return;
  }

  m_pImpl->addHeader(key, val);
}

void HttpClient::RemoveHeader(const std::string& key) {
  if (key.empty()) {
    return;
  }

  m_pImpl->removeHeader(key);
}

void HttpClient::ClearHeader() {
  //
  m_pImpl->clearHeader();
}

#define QTNETWORK_ERROR_MASK ((int32_t)0x80000000)
#define QTNETWORK_ERROR(n) (QTNETWORK_ERROR_MASK | n)

std::pair<bool, std::string> HttpClient::SyncSend(const std::string& path, const HttpMethod& method,
                                                  const std::string& body,
                                                  const HttpQueries& queries /*= HttpQueries()*/,
                                                  const HttpHeaders& headers /* = HttpHeaders()*/,
                                                  int timeoutMs /* = kDefaultTimeOutMS*/) {
  auto p = body;
  return m_pImpl->SyncSend(path, method, p.c_str(), p.length(), CONTENT_TYPE_UTF8_PLAIN_TEXT, queries, headers,
                           timeoutMs);
}

void HttpClient::Send(const std::string& path, const HttpMethod& method, const std::string& body,
                      HttpStringResponseHandler response_handler,
                      HttpTimeoutHandler timeout_handler /*= HttpTimeoutHandler()*/,
                      const HttpQueries& queries /*= HttpQueries()*/, const HttpHeaders& headers /*= HttpHeaders()*/,
                      int timeoutMs /*= kDefaultTimeOutMS*/) {
  auto p = body;
  m_pImpl->send(
      path, method, p.c_str(), p.length(), CONTENT_TYPE_UTF8_PLAIN_TEXT,
      [response_handler, timeout_handler](QNetworkReply* response) {
        // failed to perform the request
        if (!response) {
          response_handler(QTNETWORK_ERROR(QNetworkReply::UnknownNetworkError), std::string(), HttpHeaders());
          return;
        }

        // process response
        auto error = response->error();
        auto status = response->attribute(QNetworkRequest::HttpStatusCodeAttribute);
        if (QNetworkReply::NoError == error) {
          // extract headers
          HttpHeaders resHeaders;
          for (const auto& header : response->rawHeaderList()) {
            QPair<QByteArray, QByteArray> pair(header, response->rawHeader(header));
            resHeaders.insert(std::pair<std::string, std::string>(pair.first.toStdString(),  // key
                                                                  pair.second.toStdString()));
          }

          // extract body
          auto resBody = response->readAll();
          response_handler(status.toInt(), resBody.toStdString(), resHeaders);
        } else if (QNetworkReply::TimeoutError == error || QNetworkReply::OperationCanceledError == error) {
          // timeout
          timeout_handler();
        } else {
          // error
          auto msg = response->errorString().toStdString();
          if (status.canConvert<int>()) {
            response_handler(status.toInt(), msg, HttpHeaders());
          } else {
            response_handler(QTNETWORK_ERROR(error), msg, HttpHeaders());
          }
        }

        // destroy the reply object
        response->deleteLater();
      },
      queries, headers, timeoutMs);
}

void HttpClient::Send(const std::string& path, const HttpMethod& method, const X_JSON::Value& body,
                      HttpStringResponseHandler response_handler,
                      HttpTimeoutHandler timeout_handler /*= HttpTimeoutHandler()*/,
                      const HttpQueries& queries /*= HttpQueries()*/, const HttpHeaders& headers /*= HttpHeaders()*/,
                      int timeoutMs /*= kDefaultTimeOutMS*/) {
  auto p = SafeJson(body).Dump();
  m_pImpl->send(
      path, method, p.c_str(), p.length(), CONTENT_TYPE_APPLICATION_JSON,
      [response_handler, timeout_handler](QNetworkReply* response) {
        // failed to perform the request
        if (!response) {
          response_handler(QTNETWORK_ERROR(QNetworkReply::UnknownNetworkError), std::string(), HttpHeaders());
          return;
        }

        // process response
        auto error = response->error();
        auto status = response->attribute(QNetworkRequest::HttpStatusCodeAttribute);
        if (QNetworkReply::NoError == error) {
          // extract headers
          HttpHeaders resHeaders;
          for (const auto& header : response->rawHeaderList()) {
            QPair<QByteArray, QByteArray> pair(header, response->rawHeader(header));
            resHeaders.insert(std::pair<std::string, std::string>(pair.first.toStdString(),  // key
                                                                  pair.second.toStdString()));
          }

          // extract body
          auto resBody = response->readAll();
          response_handler(status.toInt(), resBody.toStdString(), resHeaders);
        } else if (QNetworkReply::TimeoutError == error || QNetworkReply::OperationCanceledError == error) {
          // timeout
          timeout_handler();
        } else {
          // error
          auto msg = response->errorString().toStdString();
          if (status.canConvert<int>()) {
            response_handler(status.toInt(), msg, HttpHeaders());
          } else {
            response_handler(QTNETWORK_ERROR(error), msg, HttpHeaders());
          }
        }

        // destroy the reply object
        response->deleteLater();
      },
      queries, headers, timeoutMs);
}

void HttpClient::Send(const std::string& path, const HttpMethod& method, const std::string& body,
                      HttpJsonResponseHandler response_handler,
                      HttpTimeoutHandler timeout_handler /*= HttpTimeoutHandler()*/,
                      const HttpQueries& queries /*= HttpQueries()*/, const HttpHeaders& headers /*= HttpHeaders()*/,
                      int timeoutMs /*= kDefaultTimeOutMS*/) {
  auto p = body;
  m_pImpl->send(
      path, method, p.c_str(), p.length(), CONTENT_TYPE_UTF8_PLAIN_TEXT,
      [response_handler, timeout_handler](QNetworkReply* response) {
        // failed to perform the request
        if (!response) {
          response_handler(QTNETWORK_ERROR(QNetworkReply::UnknownNetworkError), X_JSON::Value(), HttpHeaders());
          return;
        }

        // process response
        auto error = response->error();
        auto status = response->attribute(QNetworkRequest::HttpStatusCodeAttribute);
        if (QNetworkReply::NoError == error) {
          // extract headers
          HttpHeaders resHeaders;
          for (const auto& header : response->rawHeaderList()) {
            QPair<QByteArray, QByteArray> pair(header, response->rawHeader(header));
            resHeaders.insert(std::pair<std::string, std::string>(pair.first.toStdString(),  // key
                                                                  pair.second.toStdString()));
          }

          // extract body
          auto resBody = response->readAll();
          auto resJson = SafeJson::Parse(resBody.toStdString());
          response_handler(status.toInt(), resJson, resHeaders);
        } else if (QNetworkReply::TimeoutError == error || QNetworkReply::OperationCanceledError == error) {
          // timeout
          timeout_handler();
        } else {
          // error
          auto msg = response->errorString().toStdString();
          if (status.canConvert<int>()) {
            response_handler(status.toInt(), X_JSON::Value(msg), HttpHeaders());
          } else {
            response_handler(QTNETWORK_ERROR(error), X_JSON::Value(msg), HttpHeaders());
          }
        }

        // destroy the reply object
        response->deleteLater();
      },
      queries, headers, timeoutMs);
}

void HttpClient::Send(const std::string& path, const HttpMethod& method, const X_JSON::Value& body,
                      HttpJsonResponseHandler response_handler,
                      HttpTimeoutHandler timeout_handler /*= HttpTimeoutHandler()*/,
                      const HttpQueries& queries /*= HttpQueries()*/, const HttpHeaders& headers /*= HttpHeaders()*/,
                      int timeoutMs /*= kDefaultTimeOutMS*/) {
  auto p = SafeJson(body).Dump();
  m_pImpl->send(
      path, method, p.c_str(), p.length(), CONTENT_TYPE_APPLICATION_JSON,
      [response_handler, timeout_handler](QNetworkReply* response) {
        // failed to perform the request
        if (!response) {
          response_handler(QTNETWORK_ERROR(QNetworkReply::UnknownNetworkError), X_JSON::Value(), HttpHeaders());
          return;
        }

        // process response
        auto error = response->error();
        auto status = response->attribute(QNetworkRequest::HttpStatusCodeAttribute);
        if (QNetworkReply::NoError == error) {
          // extract headers
          HttpHeaders resHeaders;
          for (const auto& header : response->rawHeaderList()) {
            QPair<QByteArray, QByteArray> pair(header, response->rawHeader(header));
            resHeaders.insert(std::pair<std::string, std::string>(pair.first.toStdString(),  // key
                                                                  pair.second.toStdString()));
          }

          // extract body
          auto resBody = response->readAll();
          auto resJson = SafeJson::Parse(resBody.toStdString());
          response_handler(status.toInt(), resJson, resHeaders);
        } else if (QNetworkReply::TimeoutError == error || QNetworkReply::OperationCanceledError == error) {
          // timeout
          timeout_handler();
        } else {
          // error
          auto msg = response->errorString().toStdString();
          if (status.canConvert<int>()) {
            response_handler(status.toInt(), X_JSON::Value(msg), HttpHeaders());
          } else {
            response_handler(QTNETWORK_ERROR(error), X_JSON::Value(msg), HttpHeaders());
          }
        }

        // destroy the reply object
        response->deleteLater();
      },
      queries, headers, timeoutMs);
}

void HttpClient::Head(const std::string& path, HttpStringResponseHandler response_handler,
                      HttpTimeoutHandler timeout_handler /*= HttpTimeoutHandler()*/,
                      const HttpQueries& queries /*= HttpQueries()*/, const HttpHeaders& headers /*= HttpHeaders()*/,
                      int timeoutMs /*= kDefaultTimeOutMS*/) {
  Send(path, HttpMethod::eHead, X_JSON::Value(), response_handler, timeout_handler, queries, headers, timeoutMs);
}

void HttpClient::Get(const std::string& path, HttpStringResponseHandler response_handler,
                     HttpTimeoutHandler timeout_handler /*= HttpTimeoutHandler()*/,
                     const HttpQueries& queries /*= HttpQueries()*/, const HttpHeaders& headers /*= HttpHeaders()*/,
                     int timeoutMs /*= kDefaultTimeOutSeconds*/) {
  Send(path, HttpMethod::eGet, X_JSON::Value(), response_handler, timeout_handler, queries, headers, timeoutMs);
}

void HttpClient::Get(const std::string& path, HttpJsonResponseHandler response_handler,
                     HttpTimeoutHandler timeout_handler /*= HttpTimeoutHandler()*/,
                     const HttpQueries& queries /*= HttpQueries()*/, const HttpHeaders& headers /*= HttpHeaders()*/,
                     int timeoutMs /*= kDefaultTimeOutSeconds*/) {
  Send(path, HttpMethod::eGet, X_JSON::Value(), response_handler, timeout_handler, queries, headers, timeoutMs);
}

void HttpClient::Post(const std::string& path, const X_JSON::Value& body, HttpJsonResponseHandler response_handler,
                      HttpTimeoutHandler timeout_handler /*= HttpTimeoutHandler()*/,
                      const HttpQueries& queries /*= HttpQueries()*/, const HttpHeaders& headers /*= HttpHeaders()*/,
                      int timeoutMs /*= kDefaultTimeOutSeconds*/) {
  Send(path, HttpMethod::ePost, body, response_handler, timeout_handler, queries, headers, timeoutMs);
}

void HttpClient::Post(const std::string& path, const std::string& body, HttpJsonResponseHandler response_handler,
                      HttpTimeoutHandler timeout_handler /*= HttpTimeoutHandler()*/,
                      const HttpQueries& queries /*= HttpQueries()*/, const HttpHeaders& headers /*= HttpHeaders()*/,
                      int timeoutMs /*= kDefaultTimeOutSeconds*/) {
  Send(path, HttpMethod::ePost, body, response_handler, timeout_handler, queries, headers, timeoutMs);
}

void HttpClient::Post(const std::string& path, const X_JSON::Value& body, HttpStringResponseHandler response_handler,
                      HttpTimeoutHandler timeout_handler /*= HttpTimeoutHandler()*/,
                      const HttpQueries& queries /*= HttpQueries()*/, const HttpHeaders& headers /*= HttpHeaders()*/,
                      int timeoutMs /*= kDefaultTimeOutSeconds*/) {
  Send(path, HttpMethod::ePost, body, response_handler, timeout_handler, queries, headers, timeoutMs);
}

void HttpClient::Post(const std::string& path, const std::string& body, HttpStringResponseHandler response_handler,
                      HttpTimeoutHandler timeout_handler /*= HttpTimeoutHandler()*/,
                      const HttpQueries& queries /*= HttpQueries()*/, const HttpHeaders& headers /*= HttpHeaders()*/,
                      int timeoutMs /*= kDefaultTimeOutSeconds*/) {
  Send(path, HttpMethod::ePost, body, response_handler, timeout_handler, queries, headers, timeoutMs);
}

void HttpClient::DownloadFile(const std::string& url, const std::filesystem::path& path,
                              HttpDownloadHandler download_handler) {
  auto fullPath = QString::fromStdString(path.u8string());

  // create file (replace with std::ifstream ???????)
  auto file = QSharedPointer<QFile>(new QFile(fullPath));
  if (!file->open(QIODevice::WriteOnly)) {
    download_handler(file->error());
    return;
  }

  // perform download
  m_pImpl->download(
      url,
      [=](QNetworkReply* reply) mutable {
        // clean
        file->close();
        file.reset();

        // process
        if (!reply) {
          download_handler(QNetworkReply::UnknownNetworkError);
        } else {
          download_handler(reply->error());
        }
      },
      [=](QNetworkReply* reply, qint64 /*bytesReceived*/, qint64 /*bytesTotal*/) mutable {
        // receive data
        if (file && reply) {
          file->write(reply->readAll());
        }
      });
}

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
