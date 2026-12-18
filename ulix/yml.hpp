#pragma once
#include <ulix/__required_libraries/ryml/ryml.hpp>
#include <ulix/requires.hpp>
#include <ulix/types.hpp>
#include <ulix/result.hpp>
#include <ulix/path.hpp>

namespace ulx {
    class ymlv final {
        ryml::ConstNodeRef m_ref;

        struct iter {
            ryml::ConstNodeRef m_ref;
            u64 idx = 0;
            ymlv operator*() const { return m_ref[idx]; }
            iter& operator++() { idx++; return *this; }
            bool operator!=(const iter& other) const { return idx != other.idx; }
        };

        public: template<typename t_noderef>
            requires expect<t_noderef, ryml::ConstNodeRef>
        inline constexpr ymlv(t_noderef&& ref) noexcept:
            m_ref(std::forward<t_noderef>(ref)) {}

        public: inline constexpr auto is_val() const noexcept -> bool { return m_ref.is_val(); }
        public: inline constexpr auto is_seq() const noexcept -> bool { return m_ref.is_seq(); }
        public: inline constexpr auto is_map() const noexcept -> bool { return m_ref.is_map(); }
        public: inline constexpr auto has(const str& x) const noexcept -> bool { return m_ref.has_child(x.c_str()); }
        public: inline constexpr auto len() const noexcept -> u64 { return m_ref.num_children(); }
        public: inline constexpr auto str() const noexcept -> str { return ulx::str(m_ref.val().str, m_ref.val().len); }

        public: inline constexpr auto operator[](u64 x) noexcept -> ymlv { return m_ref[x]; }
        public: inline constexpr auto operator[](ulx::str x) noexcept -> ymlv { return m_ref[x.c_str()]; }

        public: inline constexpr auto begin() const noexcept -> iter { return { m_ref }; }
        public: inline constexpr auto end() const noexcept -> iter { return { m_ref, m_ref.num_children() }; }
    };

    class yml final {
        str                m_src;
        ryml::Tree         m_tree;

        public: enum failure {
            path_doesnt_exists,
            path_isnot_file,
            open_file_failed,
            yml_parse_failed
        };

        public: inline constexpr yml() noexcept = default;
        public: inline static constexpr auto from_data(const str& data) noexcept -> result<yml, failure> {
            yml ins;
            ins.m_src = data;
            ins.m_tree = ryml::parse_in_place(ins.m_src.data());

            if (ins.m_tree.rootref().invalid()) return yml_parse_failed;
            return std::move(ins);
        }

        public: inline static constexpr auto from_path(const path& pat) noexcept -> result<yml, failure> {
            auto rrs = pat.read<str>();
            if (!rrs) switch (rrs.get<path::failure>()) {
                case path::path_doesnt_exists: return path_doesnt_exists;
                case path::path_isnot_file:    return path_isnot_file;
                case path::open_file_failed:   return open_file_failed;
            } return from_data(rrs.get<str>());
        }

        public: inline constexpr auto root() noexcept -> ymlv { return m_tree.rootref(); }
    };
}
