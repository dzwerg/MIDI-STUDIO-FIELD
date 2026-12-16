/* SPDX-License-Identifier: MIT
 * OS 1.7.3 USB entry contract from RUN4 FIELD (MIT).
 * Only the Open Field loader may populate this area at boot.
 */
.section .bss
.balign 4
.global msf_usb_stock
.type msf_usb_stock, STT_OBJECT
msf_usb_stock:
    .space 20
.size msf_usb_stock, .-msf_usb_stock

.balign 4
.global msf_dispatch_stock
.type msf_dispatch_stock, STT_OBJECT
msf_dispatch_stock:
    .space 16
.size msf_dispatch_stock, .-msf_dispatch_stock
