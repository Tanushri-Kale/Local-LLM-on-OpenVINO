# Local LLM on OpenVINO

A C++ terminal-based chatbot that runs the Llama 3.2 1B Instruct model locally using OpenVINO GenAI. It uses INT4 quantization and CPU inference to enable local interaction without cloud API calls in the application code.

## How the Project Works

1. **Model Conversion:** The Llama 3.2 1B Instruct model is converted into INT4 quantized OpenVINO IR format.
2. **Model Loading:** OpenVINO GenAI loads the converted model for CPU inference.
3. **User Interaction:** Users interact with the model through a C++ terminal-based chat application.
4. **Conversation Handling:** ChatHistory maintains the conversation context across multiple interactions.
5. **Performance Measurement:** The application measures Time to First Token (TTFT) and token generation speed.