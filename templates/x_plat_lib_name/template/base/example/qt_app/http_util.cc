#include "http_util.h"

// std
#include <filesystem>
#include <fstream>

// qt
#include <QDesktopServices>
#include <QFileInfo>
#include <QKeyEvent>
#include <QMessageBox>
#include <QMetaObject>
#include <QMetaProperty>
#include <QUrl>

// base
#include "x_plat_lib_name_qt_common/http/http_client.h"

#pragma warning(disable : 4996)

namespace {

namespace GetGames {

constexpr const char Endpoint[] = "/api/getGames";
const X_PLAT_LIB_NAME_QT_COMMON::HttpMethod Method = X_PLAT_LIB_NAME_QT_COMMON::HttpMethod::eGet;

struct Query {
  std::string launcher_id;

  AUTO_SAFE_JSON_CONVERTER(GetGames::Query, launcher_id);
};

struct Request {
  // empty
};

}  // namespace GetGames

std::pair<bool, std::string> SyncSendApiMessage(
    const std::string web_base_url, const std::string endpoint, X_PLAT_LIB_NAME_QT_COMMON::HttpMethod method,
    const X_JSON::Value& headers, const X_JSON::Value& queries, const X_JSON::Value& req,
    int timeoutMs = X_PLAT_LIB_NAME_QT_COMMON::HttpClient::kDefaultTimeOutMS) {
  X_PLAT_LIB_NAME_QT_COMMON::HttpClient http_client(web_base_url);

  // convert headers
  X_PLAT_LIB_NAME_QT_COMMON::HttpQueries headerMap;
  if (headers.is_object()) {
    for (auto& element : queries.items()) {
      headerMap.insert(std::pair<std::string, std::string>(element.key(), element.value().is_string()
                                                                              ? std::string(element.value())
                                                                              : SafeJson(element.value()).Dump()));
    }
  }

  // convert queries
  X_PLAT_LIB_NAME_QT_COMMON::HttpQueries queryMap;
  if (queries.is_object()) {
    for (auto& element : queries.items()) {
      queryMap.insert(std::pair<std::string, std::string>(element.key(), element.value().is_string()
                                                                             ? std::string(element.value())
                                                                             : SafeJson(element.value()).Dump()));
    }
  }

  // send with HttpClient
  std::string req_str = SafeJson(req).Dump();
  return http_client.SyncSend(endpoint, method, req_str, queryMap, headerMap, timeoutMs);
}

}  // namespace

QString HttpUtil::SyncHttpGetGames() {
  QString base_url = "https://www.baidu.com";
  GetGames::Query query;
  query.launcher_id = "xxx";

  std::string response_info;
  auto resp = SyncSendApiMessage(base_url.toStdString(), GetGames::Endpoint, GetGames::Method, X_JSON::Value(), query,
                                 X_JSON::Value());

  if (!resp.first) {
    LOG_WARN() << " http get req failed";
    return "";
  }

  response_info = resp.second;

  QString resp_json_str = QString::fromStdString(response_info);
  return resp_json_str;
}

QString HttpUtil::SyncHttpGetBaidu() {
  QString base_url = "https://www.baidu.com";
  GetGames::Query query;
  query.launcher_id = "jGHBHlcOq1";

  std::string response_info;
  auto resp = SyncSendApiMessage(base_url.toStdString(), "", GetGames::Method, X_JSON::Value(), X_JSON::Value(),
                                 X_JSON::Value());

  if (!resp.first) {
    LOG_WARN() << " http get req failed";
    return "";
  }

  response_info = resp.second;

  QString resp_json_str = QString::fromStdString(response_info);
  return resp_json_str;
}
