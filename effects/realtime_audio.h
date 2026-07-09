#pragma once
#include <vector>
#include <cmath>

// 简单的回声效果器类
class RealtimeEcho {
private:
    std::vector<float> delay_buffer; // 延迟缓冲区
    int delay_samples;               // 延迟采样数
    float decay;                     // 衰减系数 (0.0 - 1.0)
    int write_index;                 // 写入指针

public:
    // 构造函数：初始化参数
    RealtimeEcho(int sample_rate, float delay_sec = 0.5f, float feedback = 0.4f) 
        : delay_samples(static_cast<int>(sample_rate * delay_sec)), 
          decay(feedback), 
          write_index(0) 
    {
        delay_buffer.resize(delay_samples, 0.0f);
    }

    // 核心处理函数：处理一帧音频数据
    void process(float* buffer, int num_samples) {
        for (int i = 0; i < num_samples; ++i) {
            float input = buffer[i];
            
            // 读取延迟缓冲区的旧数据
            float delayed_sample = delay_buffer[write_index];
            
            // 混合当前输入与延迟信号 (Input + Feedback * Delayed)
            float output = input + (delayed_sample * decay);
            
            // 限制幅度防止爆音 (Clipping)
            if (output > 1.0f) output = 1.0f;
            if (output < -1.0f) output = -1.0f;

            // 将混合后的信号写回缓冲区（形成反馈回路）
            delay_buffer[write_index] = output;
            
            // 更新输出缓冲区
            buffer[i] = output;

            // 移动指针
            write_index = (write_index + 1) % delay_samples;
        }
    }
};