#include "../hpp/HerionDataStructureException.hpp"

#include <stack>
#include <stdexcept>

HerionException::DataStructure::DataStructureException::DataStructureException(
    const std::string& msg, const std::string& type, const std::string& location, bool is_fatal
)
    : std::runtime_error(msg), type_(type), location_(location) {
    stack_trace_.insert(stack_trace_.begin(), location + " => " + msg);
}

std::vector<std::string> HerionException::DataStructure::DataStructureException::GetstackTaace() const {
    return stack_trace_;
}

bool HerionException::DataStructure::DataStructureException::isFatal() const {
    return is_fatal_;
}

void HerionException::DataStructure::DataStructureException::UpdateStackTrace(const std::string& stack_line) {
    stack_trace_.insert(stack_trace_.begin(), stack_line);
}

HerionException::DataStructure::DataStructureNullException::DataStructureNullException(
    const std::string& path, const std::string& location
)
    : HerionException::DataStructure::DataStructureException(
          "\033[91mData structure is nullptr\033[0m: " + path, "NULLPTR", location
      ) {
}

HerionException::DataStructure::DataStructureOutOfBoudsException::DataStructureOutOfBoudsException(
    const std::string& path, const std::string& location
)
    : HerionException::DataStructure::DataStructureException(
          "\033[91mWent out of range\033[0m: " + path, "OUT OF RANGE", location
      ) {
}

HerionException::DataStructure::DataStructureEntryNotFoundExpection::DataStructureEntryNotFoundExpection(
    const std::string& path, const std::string& location
)
    : HerionException::DataStructure::DataStructureException(
          "\033[91mEntry couldn't be found\033[0m " + path, "ENTRY NOT FOUND", location
      ) {
}
