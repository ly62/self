#include <iostream>
#include "signal_processing/core.h"
#include "signal_processing/noise_reduction.h"
#include "effects/echo.h"  // 新增头文件

int main() {
    // 1. 读取原始音频
    auto [audio, sr] = signal_processing::load_audio("input.wav");
    if (audio.empty()) return 1;

    // 2. 应用基础降噪
    auto cleaned = signal_processing::reduce_noise(audio, sr);

    // 3. 保存处理结果
    signal_processing::save_audio(cleaned, sr, "output_clean.wav");
    std::cout << "✅ 基础降噪完成！输出: output_clean.wav\n";

    // --- 这里是我们要提交的新增逻辑 ---
    std::cout << "🚀 开始应用回声效果...\n";
    // 调用我们在 realtime_audio.h 中实现的函数
    // 参数含义：降噪后的音频, 采样率, 延迟500ms, 衰减0.7
    auto echo_audio = effects::add_echo(cleaned, sr, 500, 0.7f);

    signal_processing::save_audio(echo_audio, sr, "output_echo_final.wav");
    std::cout << "✅ 回声处理完成！输出: output_echo_final.wav\n";
    // ----------------------------------

    return 0;
}