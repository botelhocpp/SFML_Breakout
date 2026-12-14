// Copyright (c) 2024 AccessHub
// All rights reserved

#pragma once

#include <concepts>

namespace breakout::utils {

template <std::floating_point T>
constexpr T centerAxis(T span, T target_size) noexcept {
    return (span - target_size) * T{0.5};
}

} // namespace breakout::utils
