#include "Logger.hpp"
#include <spdlog/spdlog.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <memory>

namespace Logger {
void init(const Config& config) {
    auto fileSink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
        config.get<std::string>("logging", "file_path"),
        config.get<std::size_t>("logging", "max_file_size"),
        config.get<std::size_t>("logging", "max_files"));
    auto consoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();

    auto logger = std::make_shared<spdlog::logger>(
        "usv", spdlog::sinks_init_list{fileSink, consoleSink});

    auto level = spdlog::level::from_str(config.get<std::string>("logging", "level"));
    logger->set_level(level);
    logger->flush_on(level);
    logger->set_pattern(config.get<std::string>("logging", "pattern"));
    spdlog::set_default_logger(logger);
}
}
