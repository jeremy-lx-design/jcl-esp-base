/*
 * Device status register: one 32-bit word, every bit set or cleared by the
 * module that owns the fact, read by everyone else in a single load.
 *
 *     uint32_t st = jcl_status();
 *     if (st & JCL_ST_SERVER) ...
 *
 * Bits 0..15 belong to the jcl libraries, bits 16..31 to the application.
 * The low byte is what devices broadcast in their beacon.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- byte 0: broadcast ---------------------------------------------- */
#define JCL_ST_ADOPTED     (1u << 0) /* in a system                       */
#define JCL_ST_WIFI        (1u << 1) /* IP up                             */
#define JCL_ST_SERVER      (1u << 2) /* MQTT connected                    */
#define JCL_ST_TIME        (1u << 3) /* clock set by SNTP                 */
#define JCL_ST_BLE_LINK    (1u << 4) /* a BLE config client is connected  */
#define JCL_ST_AUTHED      (1u << 5) /* ... and authenticated             */
#define JCL_ST_OTA_ACTIVE  (1u << 6) /* update downloading / verifying    */
#define JCL_ST_OTA_UNCONF  (1u << 7) /* new image, rollback armed         */

/* ---- byte 1 -------------------------------------------------------- */
#define JCL_ST_NET_TRIAL   (1u << 8)  /* new network settings on trial     */
#define JCL_ST_IDENTIFY    (1u << 9)  /* identify in progress              */
#define JCL_ST_SCREEN_ON   (1u << 10) /* a screen is lit                   */
#define JCL_ST_REBOOT_PEND (1u << 11) /* restart scheduled                 */
#define JCL_ST_FAULT       (1u << 15) /* something needs attention         */

/* ---- bits 16..31: application -------------------------------------- */
#define JCL_ST_APP(n)      (1u << (16 + (n)))

#define JCL_ST_BEACON_MASK 0xffu /* what goes in the beacon           */

extern volatile uint32_t g_jcl_status;

/* clang-format off */
static inline uint32_t jcl_status(void)                   { return __atomic_load_n(&g_jcl_status, __ATOMIC_RELAXED); }
static inline bool     jcl_status_has(uint32_t bits)      { return (jcl_status() & bits) == bits; }
static inline void     jcl_status_set(uint32_t bits)      { __atomic_fetch_or(&g_jcl_status, bits, __ATOMIC_RELAXED); }
static inline void     jcl_status_clear(uint32_t bits)    { __atomic_fetch_and(&g_jcl_status, ~bits, __ATOMIC_RELAXED); }
static inline void     jcl_status_put(uint32_t bits, bool on) {
    if (on) jcl_status_set(bits);
    else    jcl_status_clear(bits);
}
/* clang-format on */

#ifdef __cplusplus
}
#endif
