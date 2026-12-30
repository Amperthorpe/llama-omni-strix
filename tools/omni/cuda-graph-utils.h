#pragma once

#include "ggml-backend.h"

namespace omni {

// ggml exposes this switch through the backend registry. The registry name is
// CUDA on NVIDIA and ROCm on HIP, so always query the selected backend.
inline void enable_cuda_graph_variants(ggml_backend_t backend) {
    if (!backend) {
        return;
    }
    auto * dev = ggml_backend_get_device(backend);
    auto * reg = dev ? ggml_backend_dev_backend_reg(dev) : nullptr;
    using Setter = void (*)(bool);
    auto setter = reg ? reinterpret_cast<Setter>(ggml_backend_reg_get_proc_address(
                            reg, "ggml_backend_cuda_set_graph_variant_keys"))
                      : nullptr;
    if (setter) {
        setter(true);
    }
}

}  // namespace omni
