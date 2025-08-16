#include "protobuf_wrapper/protobuf_wrapper.h"

// stl
#include <fstream>
#include <string>

//
#include "spdlog_wrapper/log/logger.h"

//
#include "google/protobuf/util/json_util.h"
#include "simple.pb.h"

namespace {
std::string MessageToJson(const google::protobuf::Message& message) {
  google::protobuf::util::JsonPrintOptions options;
  options.always_print_fields_with_no_presence = true;
  options.preserve_proto_field_names = true;
  options.always_print_enums_as_ints = true;
  std::string result;
  auto status = google::protobuf::util::MessageToJsonString(message, &result, options);
  return result;
}
void SerializeUserAddressRequest() {
  constexpr const char kJsonStr[] = R"(
{
   "user":{
      "id":12345678,
      "name":"whitebrow",
      "email":"whitebrow_dev@163.com"
   },
   "address":{
      "street":"street one",
      "city":"shang hai",
      "state":"shang hai",
      "zip_code":"033200"
   }
}
)";
  tutorial::UserAddressRequest req;
  auto status = google::protobuf::util::JsonStringToMessage(kJsonStr, &req);
  if (!status.ok()) {
    LOG_ERROR() << "Failed to parse JSON: " << status.message();
    return;
  }
  std::string serialized_data;
  if (!req.SerializeToString(&serialized_data)) {
    LOG_ERROR() << "Failed to serialize req object.";
    return;
  }
  std::ofstream outfile("UserAddressRequest.bin", std::ios::binary);
  outfile.write(serialized_data.data(), serialized_data.size());
  outfile.close();
  LOG_INFO() << "UserAddressRequest object serialized and saved to UserAddressRequest.bin: " << MessageToJson(req);
}
void DeserializeUserAddressRequest() {
  std::ifstream infile("UserAddressRequest.bin", std::ios::binary);
  std::string serialized_data((std::istreambuf_iterator<char>(infile)), std::istreambuf_iterator<char>());
  infile.close();
  tutorial::UserAddressRequest req;
  if (!req.ParseFromString(serialized_data)) {
    LOG_ERROR() << "Failed to deserialize UserAddressRequest object.";
    return;
  }
  LOG_INFO() << "UserAddressRequest object deserialized: " << MessageToJson(req);
}
}  // namespace

BEGIN_NAMESPACE_PROTOBUF_WRAPPER

PROTOBUF_WRAPPER_API const char* GetVersion() { return "1.0.0.0"; }

PROTOBUF_WRAPPER_API void TestSimpleProto() {
  LOG_TRACE() << "";
  SerializeUserAddressRequest();
  DeserializeUserAddressRequest();
}

END_NAMESPACE_PROTOBUF_WRAPPER
