#pragma once
#include <vector>

namespace effects {

    // 添加回声效果
    // delay_ms: 延迟毫秒数, decay: 回声衰减系数
    inline std::vector<float> add_echo(const std::vector<float>& audio, int sr,
                                     int delay_ms = 300, float decay = 0.6f) {
        std::vector<float> result = audio;
        size_t delay_samples = static_cast<size_t>(delay_ms * sr / 1000.0f);

        if (delay_samples >= audio.size()) return audio;

        // 原始信号 + 延迟衰减后的信号
        for (size_t i = delay_samples; i < audio.size(); ++i) {
            result[i] += audio[i - delay_samples] * decay;
        }
        return result;
    }

} // namespace effects