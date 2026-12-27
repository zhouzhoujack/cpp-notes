#pragma once

// 扩展 logkit：让 LOGI/LOGD/LOGW/LOGE 等日志流支持直接输出 std::thread::id，
// 例如：LOGI << "thread id: " << std::this_thread::get_id();
//
// 注意：本头文件必须在 <toolkit/lkGLog.h> 之前包含，重载需要在 logkit 的
// 模板定义前可见，否则模板实例化时找不到该重载。

#include <sstream>
#include <string>
#include <thread>

namespace toolkit {
namespace logkit {

inline std::string to_string(const std::thread::id& id)
{
    std::ostringstream oss;
    oss << id;
    return oss.str();
}

} // namespace logkit
} // namespace toolkit

#include <toolkit/lkGLog.h>
