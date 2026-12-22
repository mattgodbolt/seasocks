// Copyright (c) 2013-2017, Matt Godbolt
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//
// Redistributions of source code must retain the above copyright notice, this
// list of conditions and the following disclaimer.
//
// Redistributions in binary form must reproduce the above copyright notice,
// this list of conditions and the following disclaimer in the documentation
// and/or other materials provided with the distribution.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
// AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
// IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
// ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
// LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
// CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
// ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
// POSSIBILITY OF SUCH DAMAGE.

#pragma once

#if __has_include(<version>)
#include <version>
#endif

#ifdef __cpp_lib_source_location
#define HAS_SLOC true
#include <source_location>
#elif __has_include(<experimental/source_location>)
#define HAS_SLOC true
#include <experimental/source_location>
#else
#define HAS_SLOC false
#endif

#include <memory>
#include <sstream>

namespace seasocks {

/**
 * Class to send debug logging information to.
 */
class Logger {
public:
    virtual ~Logger() = default;

    enum class Level {
        Debug,  // NB Debug is usually opted-out of at compile-time.
        Access, // Used to log page requests etc
        Info,
        Warning,
        Error,
        Severe,
    };

    virtual void log(Level level, const char* message) = 0;

    static const char* levelToString(Level level) {
        switch (level) {
            case Level::Debug:
                return "debug";
            case Level::Access:
                return "access";
            case Level::Info:
                return "info";
            case Level::Warning:
                return "warning";
            case Level::Error:
                return "ERROR";
            case Level::Severe:
                return "SEVERE";
            default:
                return "???";
        }
    }
};

namespace log {

namespace detail {

#ifdef __cpp_lib_source_location
using source_location = std::source_location;
#elif __has_include(<experimental/source_location>)
using source_location = std::experimental::source_location;
#else
struct noop_location {
    static noop_location current() {
        return noop_location{};
    }
};
using source_location = noop_location;
#endif

template <typename>
inline constexpr bool logger_ptr_type = false;

template <>
inline constexpr bool logger_ptr_type<std::shared_ptr<seasocks::Logger>> = true;

template <>
inline constexpr bool logger_ptr_type<seasocks::Logger*> = true;

#if HAS_SLOC == true
inline constexpr std::string_view sloc_fname(const source_location& loc) {
    std::string_view sv{loc.file_name()};
    if (auto p = sv.rfind('/'); p != sv.npos)
        sv.remove_prefix(p + 1);
    return sv;
}
#endif

inline void prepend_location([[maybe_unused]] std::ostringstream& os, [[maybe_unused]] const source_location& loc) {
#if HAS_SLOC == true
    os << '[' << sloc_fname(loc) << ':' << loc.line() << "] ";
#else
    (void) os;
    (void) loc;
#endif
}
}

template <typename LoggerPtr, typename... Args>
struct Debug {
    explicit Debug(const LoggerPtr& logger, Args&&... args, const detail::source_location& loc = detail::source_location::current()) {
        static_assert(detail::logger_ptr_type<LoggerPtr>);
        std::ostringstream os_;
        detail::prepend_location(os_, loc);
        (os_ << ... << std::forward<Args>(args));
        logger->log(seasocks::Logger::Level::Debug, os_.str().c_str());
    }
};

template <typename LoggerPtr, typename... Args>
struct Access {
    explicit Access(const LoggerPtr& logger, Args&&... args, const detail::source_location& loc = detail::source_location::current()) {
        static_assert(detail::logger_ptr_type<LoggerPtr>);
        std::ostringstream os_;
        detail::prepend_location(os_, loc);
        (os_ << ... << std::forward<Args>(args));
        logger->log(seasocks::Logger::Level::Access, os_.str().c_str());
    }
};

template <typename LoggerPtr, typename... Args>
struct Info {
    explicit Info(const LoggerPtr& logger, Args&&... args, const detail::source_location& loc = detail::source_location::current()) {
        static_assert(detail::logger_ptr_type<LoggerPtr>);
        std::ostringstream os_;
        detail::prepend_location(os_, loc);
        (os_ << ... << std::forward<Args>(args));
        logger->log(seasocks::Logger::Level::Info, os_.str().c_str());
    }
};

template <typename LoggerPtr, typename... Args>
struct Warning {
    explicit Warning(const LoggerPtr& logger, Args&&... args, const detail::source_location& loc = detail::source_location::current()) {
        static_assert(detail::logger_ptr_type<LoggerPtr>);
        std::ostringstream os_;
        detail::prepend_location(os_, loc);
        (os_ << ... << std::forward<Args>(args));
        logger->log(seasocks::Logger::Level::Warning, os_.str().c_str());
    }
};

template <typename LoggerPtr, typename... Args>
struct Error {
    explicit Error(const LoggerPtr& logger, Args&&... args, const detail::source_location& loc = detail::source_location::current()) {
        static_assert(detail::logger_ptr_type<LoggerPtr>);
        std::ostringstream os_;
        detail::prepend_location(os_, loc);
        (os_ << ... << std::forward<Args>(args));
        logger->log(seasocks::Logger::Level::Error, os_.str().c_str());
    }
};

template <typename LoggerPtr, typename... Args>
struct Severe {
    explicit Severe(const LoggerPtr& logger, Args&&... args, const detail::source_location& loc = detail::source_location::current()) {
        static_assert(detail::logger_ptr_type<LoggerPtr>);
        std::ostringstream os_;
        detail::prepend_location(os_, loc);
        (os_ << ... << std::forward<Args>(args));
        logger->log(seasocks::Logger::Level::Severe, os_.str().c_str());
    }
};


// Deduction guides
template <typename LoggerPtr, typename... Args>
Debug(LoggerPtr, Args&&...) -> Debug<LoggerPtr, Args...>;

template <typename LoggerPtr, typename... Args>
Access(LoggerPtr, Args&&...) -> Access<LoggerPtr, Args...>;

template <typename LoggerPtr, typename... Args>
Info(LoggerPtr, Args&&...) -> Info<LoggerPtr, Args...>;

template <typename LoggerPtr, typename... Args>
Warning(LoggerPtr, Args&&...) -> Warning<LoggerPtr, Args...>;

template <typename LoggerPtr, typename... Args>
Error(LoggerPtr, Args&&...) -> Error<LoggerPtr, Args...>;

template <typename LoggerPtr, typename... Args>
Severe(LoggerPtr, Args&&...) -> Severe<LoggerPtr, Args...>;
}

} // namespace seasocks
