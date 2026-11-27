#pragma once
#include "HerionFileException.hpp"
#include <ctime>
#include <stdexcept>
#include <string>

#pragma once

#if defined(_MSC_VER)
#define HERION_FUNCTION_SIGNATURE __FUNCSIG__
#elif defined(__GNUC__) || defined(__clang__)
#define HERION_FUNCTION_SIGNATURE __PRETTY_FUNCTION__
#else
#define HERION_FUNCTION_SIGNATURE __FUNCTION__
#endif

#define HERION_RESET "\033[0m"

#define HERION_BOLD "\033[1m"

#define HERION_RED "\033[91m"
#define HERION_YELLOW "\033[93m"
#define HERION_CYAN "\033[96m"

#include "../../Utils/hpp/Logger.hpp"

namespace HerionException::DataStructure {

    class DataStructureException : public std::runtime_error {
      protected:
        std::string type_;
        std::string location_;
        bool is_fatal_;

        std::vector<std::string> stack_trace_;
        std::vector<std::string> stack_trace_2;

      public:
        explicit DataStructureException(
            const std::string& msg,
            const std::string& type,
            const std::string& location = "UnkownLocation",
            bool is_fatal = true
        );

        void UpdateStackTrace(const std::string& stack_line);
        [[nodiscard]] std::vector<std::string> GetstackTaace() const;
        [[nodiscard]] auto isFatal() const -> bool;
    };

    class DataStructureNullException final : public DataStructureException {
      public:
        explicit DataStructureNullException(const std::string& path, const std::string& location = "UnknowLocation");
    };

    class DataStructureOutOfBoudsException final : public DataStructureException {
      public:
        explicit DataStructureOutOfBoudsException(
            const std::string& path, const std::string& location = "UnknowLocation"
        );
    };

    class DataStructureEntryNotFoundExpection final : public DataStructureException {
      public:
        explicit DataStructureEntryNotFoundExpection(
            const std::string& path, const std::string& location = "UnknowLocation"
        );
    };

} // namespace HerionException::DataStructure

#define THROW_DATASTRUCTURE_NULL(path)                                                                                 \
    throw HerionException::DataStructure::DataStructureNullException(                                                  \
        std::string(HERION_RED) + HERION_BOLD + (path) + HERION_RESET,                                                 \
        std::string(HERION_CYAN) + HERION_FUNCTION_SIGNATURE + HERION_RESET                                            \
    )

#define THROW_DATASTRUCTURE_OUT_OF_BOUNDS(path)                                                                        \
    throw HerionException::DataStructure::DataStructureOutOfBoudsException(                                            \
        std::string(HERION_RED) + HERION_BOLD + (path) + HERION_RESET,                                                 \
        std::string(HERION_CYAN) + HERION_FUNCTION_SIGNATURE + HERION_RESET                                            \
    )

#define THROW_DATASTRUCTURE_ENTRY_NOT_FOUND(path)                                                                      \
    throw HerionException::DataStructure::DataStructureEntryNotFoundExpection(                                         \
        std::string(HERION_RED) + HERION_BOLD + (path) + HERION_RESET,                                                 \
        std::string(HERION_CYAN) + HERION_FUNCTION_SIGNATURE + HERION_RESET                                            \
    )
