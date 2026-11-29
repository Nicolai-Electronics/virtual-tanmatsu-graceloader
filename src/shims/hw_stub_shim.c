// Stubs for ESP32-P4-only hardware this desktop backend has no equivalent
// for: the hardware H.264 encoder (screen recording / streaming features).
// Every one fails/no-ops in a way real apps already have to tolerate (the
// encoder is absent or disabled on several of the other boards this same
// codebase targets), so callers fall back gracefully rather than crash.
//
// USB Serial/JTAG used to live here too. It is not a stub any more -- it is
// the test kit's debug console, and it is backed by stdin in console_shim.c.

#include "cpu.h"
#include "esp_err.h"
#include "trap.h"

// ESP_H264_ERR_FAIL (see esp_h264_types.h) -- these traps don't link
// against the real h264 headers (irrelevant off real hardware), so the
// numeric value is inlined here instead.
#define ESP_H264_ERR_FAIL (-1)

void trap_esp_h264_enc_hw_new(cpu_t *cpu) {
    void **out_enc = (void **)arg_ptr(cpu, 1);
    if (out_enc != NULL) {
        *out_enc = NULL;
    }
    ret_u32(cpu, (uint32_t)ESP_H264_ERR_FAIL);
}
void trap_esp_h264_enc_open(cpu_t *cpu) {
    (void)cpu;
    ret_u32(cpu, (uint32_t)ESP_H264_ERR_FAIL);
}
void trap_esp_h264_enc_process(cpu_t *cpu) {
    (void)cpu;
    ret_u32(cpu, (uint32_t)ESP_H264_ERR_FAIL);
}
void trap_esp_h264_enc_close(cpu_t *cpu) {
    (void)cpu;
    ret_u32(cpu, (uint32_t)ESP_H264_ERR_FAIL);
}
void trap_esp_h264_enc_del(cpu_t *cpu) {
    (void)cpu;
    ret_u32(cpu, (uint32_t)ESP_H264_ERR_FAIL);
}
void trap_esp_h264_enc_hw_get_param_hd(cpu_t *cpu) {
    void **out_param = (void **)arg_ptr(cpu, 1);
    if (out_param != NULL) {
        *out_param = NULL;
    }
    ret_u32(cpu, (uint32_t)ESP_H264_ERR_FAIL);
}
void trap_esp_h264_enc_set_bitrate(cpu_t *cpu) {
    (void)cpu;
    ret_u32(cpu, (uint32_t)ESP_H264_ERR_FAIL);
}
void trap_esp_h264_enc_set_fps(cpu_t *cpu) {
    (void)cpu;
    ret_u32(cpu, (uint32_t)ESP_H264_ERR_FAIL);
}
void trap_esp_h264_enc_set_gop(cpu_t *cpu) {
    (void)cpu;
    ret_u32(cpu, (uint32_t)ESP_H264_ERR_FAIL);
}

void trap_usb_new_phy(cpu_t *cpu) {
    void **out_handle = (void **)arg_ptr(cpu, 1);
    if (out_handle != NULL) {
        *out_handle = NULL;
    }
    ret_u32(cpu, ESP_ERR_NOT_SUPPORTED);
}
void trap_usb_del_phy(cpu_t *cpu) {
    (void)cpu;
    ret_u32(cpu, ESP_OK);
}
// GPIO: this backend has no GPIOs at all (input arrives through SDL/bsp_input
// instead), but several apps' component init paths call gpio_install_isr_service()
// unconditionally and some of them ESP_ERROR_CHECK() the result. Succeeding is
// the graceful answer: the service "exists", so any handler they go on to add
// simply never fires, rather than the app aborting on the way to the menu.
void trap_gpio_install_isr_service(cpu_t *cpu) {
    (void)cpu;  // arg 0 is intr_alloc_flags, nothing here allocates an interrupt
    ret_u32(cpu, ESP_OK);
}

// MIPI DSI register access (bool mipi_dsi_hal_host_gen_read_timed_out(hal)):
// used by the ST7701 driver to read the panel's VCOM OTP. No DSI here, so
// "no timeout" is the answer that lets the caller fall back to its default.
void trap_mipi_dsi_hal_host_gen_read_timed_out(cpu_t *cpu) {
    (void)cpu;
    ret_u32(cpu, 0);
}

// Cache and address-classification queries. On the P4 these answer questions
// about the physical memory map: which cache (if any) covers an address, how
// wide its lines are, whether a pointer is in PSRAM or in the instruction
// address space. Guest memory here is one ordinary host mmap with one
// permission for the whole region (see src/loader/guest_mem.h), so there is
// nothing to answer and the honest answer is "no": no cache covers anything,
// no line size (cache_hal_get_cache_line_size()'s own header documents 0 as
// "no such cache"), no external RAM, no executable range. Apps use these to
// decide whether to esp_cache_msync() a buffer or bounce it through one the
// SDMMC driver can use; answering "no cache" is the same answer an address
// outside every cacheable range gets on the device.
void trap_cache_hal_vaddr_to_cache_level_id(cpu_t *cpu) {
    uint32_t *out_level = (uint32_t *)arg_ptr(cpu, 2);
    uint32_t *out_id    = (uint32_t *)arg_ptr(cpu, 3);
    if (out_level != NULL) {
        *out_level = 0;
    }
    if (out_id != NULL) {
        *out_id = 0;
    }
    ret_u32(cpu, 0);  // false: this address belongs to no cache
}
void trap_cache_hal_is_cache_enabled(cpu_t *cpu) {
    (void)cpu;  // args are cache level and cache type, both of which are absent here
    ret_u32(cpu, 0);
}
void trap_cache_hal_get_cache_line_size(cpu_t *cpu) {
    (void)cpu;
    ret_u32(cpu, 0);
}
void trap_esp_ptr_external_ram(cpu_t *cpu) {
    (void)cpu;  // arg 0 is the pointer; none of this process's memory is a PSRAM chip
    ret_u32(cpu, 0);
}
void trap_esp_ptr_executable(cpu_t *cpu) {
    (void)cpu;
    ret_u32(cpu, 0);
}
