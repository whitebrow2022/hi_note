#include "x_plat_lib_name_proto/x_plat_lib_name_proto.h"

#if defined(WIN32)
#include <Windows.h>
#endif

//
#include <fstream>
#include <iostream>
#include <string>

//
#include "x_plat_lib_name_base/log/logger.h"

//
#include "google/protobuf/util/json_util.h"
#include "simple.pb.h"

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_PROTO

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
      "name":"knief",
      "email":"knief@163.com"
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

X_PLAT_LIB_NAME_PROTO_API void TestProtoBuf() {
  LOG_TRACE() << "";
  SerializeUserAddressRequest();
  DeserializeUserAddressRequest();
}

END_NAMESPACE_X_PLAT_LIB_NAME_PROTO
