//
// Created by david on 16/11/2025.
//

#ifndef HERION_HERO_LOGGER_HPP
#define HERION_HERO_LOGGER_HPP

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

class Logger {
  private:
    static const std::string RED;
    static const std::string GREEN;
    static const std::string CLEAR;
    static const std::string MAGENTA;

    static bool file_logging_enabled;
    static bool stdout_logging_enabled;

    /**
     * @brief Add to the given text the color red escape codes
     *
     * @param text const std::string&
     *
     * @return std::string
     */
    static auto MakeRed(const std::string&) -> std::string;

    /**
     * @brief Add to the given text the color green escape codes
     *
     * @param text const std::string&
     *
     * @return std::string
     */
    static auto MakeGreen(const std::string&) -> std::string;

    /**
     * @brief Add to the given text the color magenta escape codes
     *
     * @param text const std::string&
     *
     * @return std::string
     */
    static auto MakeMagenta(const std::string&) -> std::string;

    /**
     * @brief Take a time and return a string formatted in [year:month:day hour:minute:second]
     *
     * @return std::string
     */
    static auto FormatTime(std::time_t) -> std::string;

  public:
    /**
     * @brief Log a message if something goes as plannet
     *
     * @param log_time std::time_t
     * @param type const std::string&
     * @param class_name const std::String&
     * @param function_name const std::string&
     * @param log_message
     */
    static auto LogOk(std::time_t, const std::string&, const std::string&, const std::string&, const std::string&)
        -> void;

    /**
     * @brief Log a message if something goes as plannet
     *
     * @param log_time std::time_t
     * @param type const std::string&
     * @param class_name const std::String&
     * @param function_name const std::string&
     * @param log_message
     */
    static auto LogErr(std::time_t, const std::string&, const std::string&, const std::string&, const std::string&)
        -> void;

    /**
     * @brief Log the given stack trace
     *
     * @param log_time std::time_t
     * @param stack_trace std::vector<std::string>&
     */
    static auto LogStackTrace(std::time_t, const std::vector<std::string>&) -> void;

    /**
     * @brief Enable logging on the STDOUT
     */
    static auto EnableSTDOUTLogging() -> void;

    /**
     * @brief Disable logging on the STDOUT
     */
    static auto DisableSTDOUTLogging() -> void;

    /**
     * @brief Clear the logging files
     */
    static auto ClearTempLoggingFiles() -> void;

    /**
     * @brief Enable logging on files
     */
    static auto EnableFILELogging() -> void;

    /**
     * @brief Disable logging on files
     */
    static auto DisableFILELogging() -> void;
};

#endif // HERION_HERO_LOGGER_HPP
