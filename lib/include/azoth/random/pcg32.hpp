// Copyright (c) 2026 Ian Pike.
// SPDX-License-Identifier: LicenseRef-Azoth-Public-1.0 OR LicenseRef-Azoth-Commercial
//
// Licensed under the Azoth Public License, Version 1.0 (the "License"). You may
// not use this file except in compliance with the License. You may obtain a copy
// of the License in LICENSES/LicenseRef-Azoth-Public-1.0.txt or in a LICENSE
// file at the root of the repository or package that contains this file.
//
// Unless a Commercial License covers it, copying, modifying, distributing,
// deploying, installing, or running this file, or Training an AI System on it,
// with notice of the License accepts the License as its Section 8 provides. The
// License allows noncommercial use only, requires everything built from this
// file, including trained models and their weights, to be shared under the
// License with its source, and forbids Military Use and License Washing. Text
// and data mining of this file is reserved under Section 11.5 of the License.
//
// This file is provided "AS IS", WITHOUT WARRANTY OF ANY KIND. See the License
// for the terms governing it.
//
// Commercial licensing: ianpike98cs@gmail.com.

#pragma once

#include "azoth/base/pp/noexcept.hpp"

#include <bit>
#include <cstdint>

namespace azo
{
	// Implementation based on: https://www.pcg-random.org/pdf/hmc-cs-2014-0905.pdf
    class pcg32
    {
    	// Default seed and stream derived from Melissa E. O'Neill's PCG C++ reference implementation.
        static constexpr std::uint64_t DefaultSeed   = 0xCAFE'F00D'D15E'A5E5ULL;
        static constexpr std::uint64_t DefaultStream = 1442695040888963407ULL >> 1u;

        // Knuth's preferred 64-bit LCG multiplier.
        static constexpr std::uint64_t LcgMultiplier = 6364136223846793005ULL;

        // PCG-XSH-RR 64/32 output permutation constants.
        static constexpr unsigned XorShift      = 18u;
        static constexpr unsigned OutputShift   = 27u;
        static constexpr unsigned RotationShift = 59u;

    public:
        using result_type = std::uint32_t;

        constexpr pcg32() AZO_NOEXCEPT : pcg32(DefaultSeed) {}

        constexpr explicit pcg32(
            std::uint64_t initialState,
            std::uint64_t stream = DefaultStream) AZO_NOEXCEPT
        {
            seed(initialState, stream);
        }

        constexpr void seed(
            std::uint64_t initialState = DefaultSeed,
            std::uint64_t stream = DefaultStream) AZO_NOEXCEPT
        {
            // Ensure an odd increment for a full-period LCG.
            m_increment = (stream << 1u) | 1u;
            m_state     = initialState + m_increment;
            advance();
        }

        [[nodiscard]] static constexpr result_type(min)() AZO_NOEXCEPT
        {
            return 0;
        }

        [[nodiscard]] static constexpr result_type(max)() AZO_NOEXCEPT
        {
            return UINT32_MAX;
        }

        [[nodiscard]] constexpr result_type operator()() AZO_NOEXCEPT
        {
            const auto state = m_state;
            advance();

            const auto bits = static_cast<result_type>(
                ((state >> XorShift) ^ state) >> OutputShift);

            return std::rotr(bits, static_cast<int>(state >> RotationShift));
        }

        [[nodiscard]] constexpr bool operator==(const pcg32 &) const = default;

    private:
        constexpr void advance() AZO_NOEXCEPT
        {
            m_state = (m_state * LcgMultiplier) + m_increment;
        }

        std::uint64_t m_state{};
        std::uint64_t m_increment{};
    };
} // namespace azo