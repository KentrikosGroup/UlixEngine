#pragma once
#include <memory>
#include <ulix/__required_libraries/rapidjson/document.h>
#include <ulix/requires.hpp>
#include <ulix/types.hpp>
#include <ulix/result.hpp>
#include <ulix/path.hpp>
#include <ulix/rtprints.hpp>

namespace ulx {
    class array final {};
    class object final {};
    
    class jsonv final {
        rapidjson::Value* m_value = nullptr;

        struct iter {
            rapidjson::Value* m_val = nullptr;
            rapidjson::SizeType idx = 0;

            jsonv operator*() const { return jsonv((*m_val)[idx]); }
            iter& operator++() { ++idx; return *this; }
            bool operator!=(const iter& o) const { return idx != o.idx; }
        };

        public: inline constexpr jsonv(rapidjson::Value& val) noexcept : m_value(&val) {}
        public: inline constexpr jsonv(rapidjson::Document& doc) noexcept : m_value(&doc) {}

        public: template<typename t_valtype>
            requires std::is_same_v<t_valtype, bool>   || 
                     std::is_same_v<t_valtype, array>  ||
                     std::is_same_v<t_valtype, str>    ||
                     std::is_same_v<t_valtype, null>   || 
                     std::is_same_v<t_valtype, object> ||
                     std::is_same_v<t_valtype, f32>    || std::is_same_v<t_valtype, f64>    ||
                     std::is_same_v<t_valtype, i32>    || std::is_same_v<t_valtype, i64>    ||
                     std::is_same_v<t_valtype, u32>    || std::is_same_v<t_valtype, u64>
        inline constexpr auto is() const noexcept -> bool { 
            if constexpr (std::is_same_v<t_valtype, bool>) return m_value->IsBool();
            else if constexpr (std::is_same_v<t_valtype, array>) return m_value->IsArray();
            else if constexpr (std::is_same_v<t_valtype, ulx::str>) return m_value->IsString();
            else if constexpr (std::is_same_v<t_valtype, null>) return m_value->IsNull();
            else if constexpr (std::is_same_v<t_valtype, object>) return m_value->IsObject();
            else if constexpr (std::is_same_v<t_valtype, f32>) return m_value->IsFloat();
            else if constexpr (std::is_same_v<t_valtype, f64>) return m_value->IsDouble();
            else if constexpr (std::is_same_v<t_valtype, i32>) return m_value->IsInt();
            else if constexpr (std::is_same_v<t_valtype, i64>) return m_value->IsInt64();
            else if constexpr (std::is_same_v<t_valtype, u32>) return m_value->IsUint();
            else if constexpr (std::is_same_v<t_valtype, u64>) return m_value->IsUint64();
        }

        public: inline constexpr auto has(const str& x) const noexcept -> bool { return m_value->IsObject() && m_value->HasMember(x.c_str()); }

        public: template<typename t_valtype>
            requires std::is_same_v<t_valtype, bool>   || 
                     std::is_same_v<t_valtype, str>    ||
                     std::is_same_v<t_valtype, null>   || 
                     std::is_same_v<t_valtype, f32>    || std::is_same_v<t_valtype, f64>    ||
                     std::is_same_v<t_valtype, i32>    || std::is_same_v<t_valtype, i64>    ||
                     std::is_same_v<t_valtype, u32>    || std::is_same_v<t_valtype, u64>
        inline constexpr auto get() const noexcept -> t_valtype { 
            if constexpr (std::is_same_v<t_valtype, bool>) return m_value->GetBool();
            else if constexpr (std::is_same_v<t_valtype, ulx::str>) return m_value->GetString();
            else if constexpr (std::is_same_v<t_valtype, null>) return null();
            else if constexpr (std::is_same_v<t_valtype, f32>) return m_value->GetFloat();
            else if constexpr (std::is_same_v<t_valtype, f64>) return m_value->GetDouble();
            else if constexpr (std::is_same_v<t_valtype, i32>) return m_value->GetInt();
            else if constexpr (std::is_same_v<t_valtype, i64>) return m_value->GetInt64();
            else if constexpr (std::is_same_v<t_valtype, u32>) return m_value->GetUint();
            else if constexpr (std::is_same_v<t_valtype, u64>) return m_value->GetUint64();
        }
            
        public: inline constexpr auto len() const noexcept -> u64 {
            if (m_value->IsArray())  return m_value->Size();
            if (m_value->IsObject()) return m_value->MemberCount();
            return 0;
        }

        public: inline constexpr auto operator[](u64 x) noexcept -> jsonv { return jsonv((*m_value)[x]); }
        public: inline constexpr auto operator[](ulx::str x) noexcept -> jsonv { return jsonv((*m_value)[x.c_str()]); }
        public: inline constexpr auto begin() const noexcept -> iter { return { m_value, 0 }; }
        public: inline constexpr auto end()   const noexcept -> iter { return { m_value, m_value ? m_value->Size() : 0 }; }
    };

    class json final {
        std::shared_ptr<rapidjson::Document> m_doc = std::make_shared<rapidjson::Document>();

        public: enum failure {
            path_doesnt_exists,
            path_isnot_file,
            open_file_failed,
            json_parse_failed
        };

        public: inline constexpr json() noexcept = default;
        public: inline static auto from_data(const str& data) noexcept -> result<json, failure> {
            ulx::println("b");
            json ins;
            ulx::println("c");
            ins.m_doc->Parse(data.c_str(), data.size());
            ulx::println("d");
            if (ins.m_doc->HasParseError()) return json_parse_failed;
            return std::move(ins);
        }

        public: inline static auto from_path(const path& pat) noexcept -> result<json, failure> {
            auto rrs = pat.read<str>();
            if (!rrs) switch (rrs.get<path::failure>()) {
                case path::path_doesnt_exists: return path_doesnt_exists;
                case path::path_isnot_file:    return path_isnot_file;
                case path::open_file_failed:   return open_file_failed;
            }
            return from_data(rrs.get<str>());
        }

        public: inline constexpr auto root() noexcept -> jsonv { return jsonv(*m_doc); }
    };
}