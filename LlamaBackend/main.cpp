#include <iostream>
#include <string>
#include <iomanip>

#include "openvino/genai/llm_pipeline.hpp"

int main() {
    try {
        std::cout << "[INFO] Loading Llama model with OpenVINO GenAI..." << std::endl;

        ov::genai::LLMPipeline pipeline("llama_model", "CPU");

        std::cout << "[INFO] Model loaded successfully." << std::endl;

        ov::genai::GenerationConfig config;
        config.max_new_tokens = 128;
        config.temperature = 0.6f;

        ov::genai::ChatHistory history;

        std::cout << std::endl;
        std::cout << "=== Local Llama Chat ===" << std::endl;
        std::cout << "Type 'exit' to stop." << std::endl;

        while (true) {
            std::cout << std::endl;
            std::cout << "Enter your prompt: ";

            std::string prompt;
            std::getline(std::cin, prompt);

            if (prompt == "exit") {
                break;
            }

            if (prompt.empty()) {
                continue;
            }

            history.push_back({
                {"role", "user"},
                {"content", prompt}
            });

            std::cout << "LLM: ";

            auto result = pipeline.generate(history, config);

            std::string response = result;

            history.push_back({
                {"role", "assistant"},
                {"content", response}
            }); 

            std::cout << response << std::endl;

            auto& metrics = result.perf_metrics;
            
            std::cout << std::fixed << std::setprecision(2);

            std::cout << "\n--- Performance Metrics ---" << std::endl;

            std::cout << "Generated Tokens: "
                    << metrics.get_num_generated_tokens() << std::endl;

            std::cout << "TTFT: "
                    << metrics.get_ttft().mean << " ms" << std::endl;

            std::cout << "Throughput: "
                    << metrics.get_throughput().mean << " tokens/sec" << std::endl;

            std::cout << "Generation Time: "
                    << metrics.get_generate_duration().mean << " ms" << std::endl;
        }

        std::cout << std::endl;
        std::cout << "[INFO] Chat ended." << std::endl;

        return 0;
    }
    catch (const std::exception& error) {
        std::cerr << "[ERROR] " << error.what() << std::endl;
        return 1;
    }
}