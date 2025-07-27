#include "hello_json.h"

// stl
#include <iostream>

// spdlog
#include "spdlog_wrapper/log/logger.h"

//
#include "json_wrapper/json/json.h"

namespace {
struct Req {
  std::string query_id{0};

  struct _Item {
    std::string name;

    AUTO_SAFE_JSON_CONVERTER(_Item, name);
  } item;

  AUTO_SAFE_JSON_CONVERTER(Req, query_id, item);
};
struct Resp {
  std::string query_id{0};

  struct _Item {
    std::string name;

    AUTO_SAFE_JSON_CONVERTER(_Item, name);
  } item;

  AUTO_SAFE_JSON_CONVERTER(Resp, query_id, item);
};

struct Person {
  std::string name;
  std::string mail;
  std::string phone;
  std::string address;

  AUTO_SAFE_JSON_CONVERTER(Person, name, mail, phone, address);
};
}  // namespace

void DoWork() {
  LOG_TRACE() << "trace begin: ";
  LOG_TRACE() << "trace end";
  LOG_DEBUG() << "debug begin: ";
  LOG_DEBUG() << "debug end";
  LOG_INFO() << "info begin: ";

  {
    Req req;
    req.item.name = "req_name";
    req.query_id = "req_id";

    LOG_INFO() << "req: " << SafeJson(req).Dump();
  }
  {
    Resp resp;
    resp.item.name = "resp_name";
    resp.query_id = "resp_id";

    LOG_INFO() << "req: " << SafeJson(resp).Dump();
  }
  {
    constexpr char kPersonJson[] = R"(
{
  "name": "liang",
  "email": "liang.xu@163.com",
  "phone": "12345678900",
  "address": "fengxian"
}
)";
    Person person;
    nlohmann::json json = SafeJson::Parse(kPersonJson);
    json.template get_to<Person>(person);
    LOG_INFO() << "person: " << SafeJson(person).Dump();
  }

  LOG_INFO() << "info end";
  LOG_WARN() << "warn begin: ";
  LOG_WARN() << "warn end";
  LOG_ERROR() << "error begin: ";
  LOG_ERROR() << "error end";
  LOG_CRITICAL() << "critical begin: ";
  LOG_CRITICAL() << "critical end";
}

int main() {
  // init log
  std::string app_cache_dir = GetAppCacheDir();
  std::string log_full_path = app_cache_dir;
#if defined(WIN32)
  log_full_path += "\\";
#else
  log_full_path += "/";
#endif
  log_full_path += "hello_spdlog.log";
  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->InitLog(log_full_path);

  DoWork();

  SPDLOG_WRAPPER::SpdLogLogger::GetInstance()->UnInitLog();
  return 0;
}
