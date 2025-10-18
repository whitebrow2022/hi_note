#pragma once

#include "x_plat_lib_name_qt_common/x_plat_lib_name_qt_common_export.h"

// stl headers
#include <functional>
#include <map>
#include <memory>
#include <string>

// x_base
#include "x_plat_lib_name_base/json/json.h"

// other
#include "x_plat_lib_name_qt_common/http/http_types.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

using HttpQueries = std::multimap<std::string, std::string>;

using HttpHeaders = std::multimap<std::string, std::string>;

using HttpTimeoutHandler = std::function<void()>;

template <typename PayloadT_>
using HttpResponseHandler =
    std::function<void(int /*status*/, const PayloadT_& /*payload*/, const HttpHeaders& /*headers*/)>;

using HttpStringResponseHandler = HttpResponseHandler<std::string>;

using HttpJsonResponseHandler = HttpResponseHandler<X_JSON::Value>;

using HttpDownloadHandler = std::function<void(int /*status*/)>;

class HttpClientImplementation;
class X_PLAT_LIB_NAME_QT_COMMON_API HttpClient {
 public:
  enum {
    kDefaultTimeOutMS = 5000,
  };

  explicit HttpClient(const std::string& baseUri);

  HttpClient();

  ~HttpClient();

  void AddHeader(const std::string& key, const std::string& val);

  void RemoveHeader(const std::string& key);

  void ClearHeader();

  std::pair<bool, std::string> SyncSend(const std::string& path, const HttpMethod& method, const std::string& body,
                                        const HttpQueries& queries = HttpQueries(),
                                        const HttpHeaders& headers = HttpHeaders(), int timeoutMs = kDefaultTimeOutMS);

  void Send(const std::string& path, const HttpMethod& method, const std::string& body,
            HttpStringResponseHandler response_handler, HttpTimeoutHandler timeout_handler = HttpTimeoutHandler(),
            const HttpQueries& queries = HttpQueries(), const HttpHeaders& headers = HttpHeaders(),
            int timeoutMs = kDefaultTimeOutMS);

  void Send(const std::string& path, const HttpMethod& method, const X_JSON::Value& body,
            HttpStringResponseHandler response_handler, HttpTimeoutHandler timeout_handler = HttpTimeoutHandler(),
            const HttpQueries& queries = HttpQueries(), const HttpHeaders& headers = HttpHeaders(),
            int timeoutMs = kDefaultTimeOutMS);

  void Send(const std::string& path, const HttpMethod& method, const std::string& body,
            HttpJsonResponseHandler response_handler, HttpTimeoutHandler timeout_handler = HttpTimeoutHandler(),
            const HttpQueries& queries = HttpQueries(), const HttpHeaders& headers = HttpHeaders(),
            int timeoutMs = kDefaultTimeOutMS);

  void Send(const std::string& path, const HttpMethod& method, const X_JSON::Value& body,
            HttpJsonResponseHandler response_handler, HttpTimeoutHandler timeout_handler = HttpTimeoutHandler(),
            const HttpQueries& queries = HttpQueries(), const HttpHeaders& headers = HttpHeaders(),
            int timeoutMs = kDefaultTimeOutMS);

  void Head(const std::string& path, HttpStringResponseHandler response_handler,
            HttpTimeoutHandler timeout_handler = HttpTimeoutHandler(), const HttpQueries& queries = HttpQueries(),
            const HttpHeaders& headers = HttpHeaders(), int timeoutMs = kDefaultTimeOutMS);

  void Get(const std::string& path, HttpStringResponseHandler response_handler,
           HttpTimeoutHandler timeout_handler = HttpTimeoutHandler(), const HttpQueries& queries = HttpQueries(),
           const HttpHeaders& headers = HttpHeaders(), int timeoutMs = kDefaultTimeOutMS);

  void Get(const std::string& path, HttpJsonResponseHandler response_handler,
           HttpTimeoutHandler timeout_handler = HttpTimeoutHandler(), const HttpQueries& queries = HttpQueries(),
           const HttpHeaders& headers = HttpHeaders(), int timeoutMs = kDefaultTimeOutMS);

  void Post(const std::string& path, const X_JSON::Value& body, HttpJsonResponseHandler response_handler,
            HttpTimeoutHandler timeout_handler = HttpTimeoutHandler(), const HttpQueries& queries = HttpQueries(),
            const HttpHeaders& headers = HttpHeaders(), int timeoutMs = kDefaultTimeOutMS);

  void Post(const std::string& path, const std::string& body, HttpJsonResponseHandler response_handler,
            HttpTimeoutHandler timeout_handler = HttpTimeoutHandler(), const HttpQueries& queries = HttpQueries(),
            const HttpHeaders& headers = HttpHeaders(), int timeoutMs = kDefaultTimeOutMS);

  void Post(const std::string& path, const X_JSON::Value& body, HttpStringResponseHandler response_handler,
            HttpTimeoutHandler timeout_handler = HttpTimeoutHandler(), const HttpQueries& queries = HttpQueries(),
            const HttpHeaders& headers = HttpHeaders(), int timeoutMs = kDefaultTimeOutMS);

  void Post(const std::string& path, const std::string& body, HttpStringResponseHandler response_handler,
            HttpTimeoutHandler timeout_handler = HttpTimeoutHandler(), const HttpQueries& queries = HttpQueries(),
            const HttpHeaders& headers = HttpHeaders(), int timeoutMs = kDefaultTimeOutMS);

  void DownloadFile(const std::string& url,             //
                    const std::filesystem::path& path,  //
                    HttpDownloadHandler download_handler);

 private:
  HttpClientImplementation* m_pImpl{nullptr};
};

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
