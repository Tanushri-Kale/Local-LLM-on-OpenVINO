from optimum.intel.openvino import (
    OVModelForCausalLM,
    OVWeightQuantizationConfig
)
from transformers import AutoTokenizer

model_id = "unsloth/Llama-3.2-1B-Instruct"

print("[1/3] Downloading raw Llama 3.2 model weights from Hugging Face...")

# Configure explicit 4-bit weight quantization
quantization_config = OVWeightQuantizationConfig(
    dtype="int4"
)

# Export the model with INT4 weight quantization
model = OVModelForCausalLM.from_pretrained(
    model_id,
    export=True,
    quantization_config=quantization_config
)

tokenizer = AutoTokenizer.from_pretrained(model_id)

print("[2/3] Saving OpenVINO model and tokenizer assets...")

model.save_pretrained("build/Release/llama_model")
tokenizer.save_pretrained("build/Release/llama_model")

print("[3/3] Success! OpenVINO INT4 model exported.")
