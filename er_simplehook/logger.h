//#pragma once
//#include <cstdarg>
//#include <cstdio>
//#include <fmt/color.h>
//#include <fmt/core.h>
//#include <fstream>
//#include <mutex>
//
//class Logger {
//public:
//	enum class LogType {
//		INFO,
//		WARN,
//		ERR,
//		DEBUG,
//	};
//
//	static void log(LogType level, const char* format, ...) {
//		va_list args;
//		va_start(args, format);
//
//		switch (level) {
//			case LogType::INFO:
//				fmt::print(fg(fmt::color::green), "[INFO]\t");
//				break;
//			case LogType::WARN:
//				fmt::print(fg(fmt::color::yellow), "[WARN]\t");
//				break;
//			case LogType::ERR:
//				fmt::print(fg(fmt::color::red), "[ERROR]\t");
//				break;
//			case LogType::DEBUG:
//				fmt::print(fg(fmt::color::blue), "[DEBUG]\t");
//				break;
//		}
//
//		vprintf(format, args);
//		fmt::print("\n");
//
//		va_end(args);
//	}
//};
//
//#define LOG_ERROR(format, ...) Logger::log(Logger::LogType::ERR, format, __VA_ARGS__)
//#define LOG_WARN(format, ...) Logger::log(Logger::LogType::WARN, format, __VA_ARGS__)
//#define LOG_INFO(format, ...) Logger::log(Logger::LogType::INFO, format, __VA_ARGS__)
//#define LOG_DEBUG(format, ...) Logger::log(Logger::LogType::DEBUG, format, __VA_ARGS__)
//
//
//class FileLogger {
//public:
//	static FileLogger& Get() {
//		static FileLogger instance;
//		return instance;
//	}
//
//	template<typename... Args>
//	void Log(const std::string& format, Args&&... args) {
//		std::lock_guard<std::mutex> lock(m_mutex);
//		if (m_logFile.is_open()) {
//			m_logFile << fmt::format(format, std::forward<Args>(args)...) << std::endl;
//		}
//	}
//
//private:
//	FileLogger() {
//		m_logFile.open("ergame_log.txt", std::ios::out | std::ios::trunc);
//	}
//
//	~FileLogger() {
//		if (m_logFile.is_open()) {
//			m_logFile.close();
//		}
//	}
//
//	// Delete copy and assignment operators
//	FileLogger(const FileLogger&) = delete;
//	void operator=(const FileLogger&) = delete;
//
//	std::ofstream m_logFile;
//	std::mutex m_mutex;
//};
//
//#define LOG_FILE(format, ...) FileLogger::Get().Log(format, __VA_ARGS__)
