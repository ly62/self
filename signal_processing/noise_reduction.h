#pragma once
#include <vector>
#include <cmath>

namespace signal_processing {

    /// 替换原 reduce_noise 函数
    inline std::vector<float> reduce_noise(const std::vector<float>& audio, int sr, float noise_duration = 0.5f) {
        // [省略噪声样本提取代码，与原版相同...]

        // === 关键改进：谱减法 ===
        const size_t n_fft = 1024;  // FFT窗口大小
        const size_t hop_length = n_fft / 4;
        const size_t frame_count = (audio.size() - n_fft) / hop_length;

        // 1. 计算噪声频谱
        std::vector<float> noise_spectrum(n_fft / 2 + 1, 0.0f);
        for (size_t i = 0; i < noise_samples; ++i) {
            // 简单汉宁窗
            float windowed = audio[i] * 0.5f * (1 - std::cos(2 * M_PI * i / noise_samples));
            noise_spectrum[i % noise_spectrum.size()] += windowed;
        }
        // 归一化
        for (auto& val : noise_spectrum) val /= noise_samples;

        // 2. 处理每一帧
        std::vector<float> output(audio.size(), 0.0f);
        for (size_t frame = 0; frame < frame_count; ++frame) {
            size_t start = frame * hop_length;
            std::vector<float> frame_spectrum(n_fft / 2 + 1, 0.0f);

            // 加窗并计算幅度谱
            for (size_t i = 0; i < n_fft; ++i) {
                float windowed = audio[start + i] * 0.5f * (1 - std::cos(2 * M_PI * i / n_fft));
                frame_spectrum[i / 2] += std::abs(windowed);  // 简化处理（实际需FFT）
            }

            // 谱减法：减去噪声频谱
            for (size_t i = 0; i < frame_spectrum.size(); ++i) {
                frame_spectrum[i] = std::max(0.0f, frame_spectrum[i] - 1.2f * noise_spectrum[i]);
            }

            // 重构时域信号（简化版）
            for (size_t i = 0; i < n_fft; ++i) {
                output[start + i] += frame_spectrum[i / 2] * 0.5f * (1 - std::cos(2 * M_PI * i / n_fft));
            }
        }
        return output;
    }

} // namespace signal_processing