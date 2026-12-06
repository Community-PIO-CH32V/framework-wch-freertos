/*
 * FreeRTOS Kernel <DEVELOPMENT BRANCH>
 * Copyright (C) 2021 Amazon.com, Inc. or its affiliates. All Rights Reserved.
 *
 * SPDX-License-Identifier: MIT
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
 * FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 * COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 * IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 * https://www.FreeRTOS.org
 * https://github.com/FreeRTOS
 *
 */


#ifndef PORTMACRO_H
#define PORTMACRO_H

/* *INDENT-OFF* */
#ifdef __cplusplus
    extern "C" {
#endif
/* *INDENT-ON* */

/*-----------------------------------------------------------
 * Port specific definitions.
 *
 * The settings in this file configure FreeRTOS correctly for the
 * given hardware and compiler.
 *
 * These settings should not be altered.
 *-----------------------------------------------------------
 */

/* Type definitions. */
#if __riscv_xlen == 64
    #define portSTACK_TYPE           uint64_t
    #define portBASE_TYPE            int64_t
    #define portUBASE_TYPE           uint64_t
    #define portMAX_DELAY            ( TickType_t ) 0xffffffffffffffffUL
    #define portPOINTER_SIZE_TYPE    uint64_t
#elif __riscv_xlen == 32
    #define portSTACK_TYPE           uint32_t
    #define portBASE_TYPE            int32_t
    #define portUBASE_TYPE           uint32_t
    #define portMAX_DELAY            ( TickType_t ) 0xffffffffUL
#else /* if __riscv_xlen == 64 */
    #error "Assembler did not define __riscv_xlen"
#endif /* if __riscv_xlen == 64 */

typedef portSTACK_TYPE   StackType_t;
typedef portBASE_TYPE    BaseType_t;
typedef portUBASE_TYPE   UBaseType_t;
typedef portUBASE_TYPE   TickType_t;

/* Legacy type definitions. */
#define portCHAR                   char
#define portFLOAT                  float
#define portDOUBLE                 double
#define portLONG                   long
#define portSHORT                  short

/* 32-bit tick type on a 32-bit architecture, so reads of the tick count do
 * not need to be guarded with a critical section. */
#define portTICK_TYPE_IS_ATOMIC    1
/*-----------------------------------------------------------*/

/* Architecture specifics. */
#define portSTACK_GROWTH          ( -1 )
#define portTICK_PERIOD_MS        ( ( TickType_t ) 1000 / configTICK_RATE_HZ )
#ifdef __riscv_32e
    #define portBYTE_ALIGNMENT    8     /* RV32E uses RISC-V EABI with reduced stack alignment requirements */
#else
    #define portBYTE_ALIGNMENT    16
#endif
/*-----------------------------------------------------------*/

/* Scheduler utilities. */
extern void vTaskSwitchContext( void );
#define portYIELD() \
do{\
    __disable_irq(); \
    NVIC_SetPendingIRQ(Software_IRQn); \
    while(NVIC_GetPendingIRQ(Software_IRQn) != SET); \
    __enable_irq();\
}while(0)
#define portEND_SWITCHING_ISR( xSwitchRequired ) do { if( xSwitchRequired ) portYIELD(); } while( 0 )
#define portYIELD_FROM_ISR( x )    portEND_SWITCHING_ISR( x )
/*-----------------------------------------------------------*/

/* Critical section management. */
extern void vPortEnterCritical( void );
extern void vPortExitCritical( void );
extern portUBASE_TYPE xPortSetInterruptMask(void);
extern void vPortClearInterruptMask(portUBASE_TYPE uvalue);

#define portSET_INTERRUPT_MASK_FROM_ISR()  xPortSetInterruptMask()
#define portCLEAR_INTERRUPT_MASK_FROM_ISR( uxSavedStatusValue )  vPortClearInterruptMask(uxSavedStatusValue)
#define portDISABLE_INTERRUPTS() \
do{\
    __asm volatile( "csrw mstatus,%0" ::"r"(0x7800) );\
    __asm volatile ("fence.i");\
}while(0)
#define portENABLE_INTERRUPTS()		__asm volatile( "csrw mstatus,%0" ::"r"(0x1888) )
#define portENTER_CRITICAL()	vPortEnterCritical()
#define portEXIT_CRITICAL()		vPortExitCritical()

/*-----------------------------------------------------------*/

/* switch interrupt sp, sp is saved at first task switch. */

#define GET_INT_SP()   __asm volatile("csrrw sp,mscratch,sp")
#define FREE_INT_SP()  __asm volatile("csrrw sp,mscratch,sp")

/*
 * INT_STACK_IRQ_HANDLER(name) defines the interrupt handler <name> whose body
 * runs on the interrupt stack (mscratch holds its top while a task runs):
 *
 *     INT_STACK_IRQ_HANDLER(SysTick_Handler)
 *     {
 *         ...
 *     }
 *
 * WCH's handlers switched with GET_INT_SP()/FREE_INT_SP() inside an
 * __attribute__((interrupt)) function. The compiler does not know that sp
 * changes there: anything it keeps on the stack between the two (a local
 * array, a spilled register) is addressed through the wrong sp, i.e. written
 * past the top of the interrupt stack. Here a naked stub switches the stack
 * first, saves the caller-saved registers on the interrupt stack and calls
 * the body as an ordinary function, so the compiler never sees the switch.
 * The registers are saved even if the hardware stacked them already (HPE),
 * so the handler does not depend on the HPE configuration or on the
 * compiler's "WCH-Interrupt-fast" attribute.
 */
#ifndef INT_STACK_IRQ_HANDLER
#if defined(__riscv_32e)
#define INT_STACK_IRQ_SAVE_ \
    "addi sp, sp, -48\n" \
    "sw ra, 0(sp)\n" \
    "sw t0, 4(sp)\n" \
    "sw t1, 8(sp)\n" \
    "sw t2, 12(sp)\n" \
    "sw a0, 16(sp)\n" \
    "sw a1, 20(sp)\n" \
    "sw a2, 24(sp)\n" \
    "sw a3, 28(sp)\n" \
    "sw a4, 32(sp)\n" \
    "sw a5, 36(sp)\n"
#define INT_STACK_IRQ_RESTORE_ \
    "lw ra, 0(sp)\n" \
    "lw t0, 4(sp)\n" \
    "lw t1, 8(sp)\n" \
    "lw t2, 12(sp)\n" \
    "lw a0, 16(sp)\n" \
    "lw a1, 20(sp)\n" \
    "lw a2, 24(sp)\n" \
    "lw a3, 28(sp)\n" \
    "lw a4, 32(sp)\n" \
    "lw a5, 36(sp)\n" \
    "addi sp, sp, 48\n"
#elif !defined(__riscv_flen)
#define INT_STACK_IRQ_SAVE_ \
    "addi sp, sp, -64\n" \
    "sw ra, 0(sp)\n" \
    "sw t0, 4(sp)\n" \
    "sw t1, 8(sp)\n" \
    "sw t2, 12(sp)\n" \
    "sw a0, 16(sp)\n" \
    "sw a1, 20(sp)\n" \
    "sw a2, 24(sp)\n" \
    "sw a3, 28(sp)\n" \
    "sw a4, 32(sp)\n" \
    "sw a5, 36(sp)\n" \
    "sw a6, 40(sp)\n" \
    "sw a7, 44(sp)\n" \
    "sw t3, 48(sp)\n" \
    "sw t4, 52(sp)\n" \
    "sw t5, 56(sp)\n" \
    "sw t6, 60(sp)\n"
#define INT_STACK_IRQ_RESTORE_ \
    "lw ra, 0(sp)\n" \
    "lw t0, 4(sp)\n" \
    "lw t1, 8(sp)\n" \
    "lw t2, 12(sp)\n" \
    "lw a0, 16(sp)\n" \
    "lw a1, 20(sp)\n" \
    "lw a2, 24(sp)\n" \
    "lw a3, 28(sp)\n" \
    "lw a4, 32(sp)\n" \
    "lw a5, 36(sp)\n" \
    "lw a6, 40(sp)\n" \
    "lw a7, 44(sp)\n" \
    "lw t3, 48(sp)\n" \
    "lw t4, 52(sp)\n" \
    "lw t5, 56(sp)\n" \
    "lw t6, 60(sp)\n" \
    "addi sp, sp, 64\n"
#elif __riscv_flen == 32 && defined(__riscv_float_abi_soft)
#define INT_STACK_IRQ_SAVE_ \
    "addi sp, sp, -208\n" \
    "sw ra, 0(sp)\n" \
    "sw t0, 4(sp)\n" \
    "sw t1, 8(sp)\n" \
    "sw t2, 12(sp)\n" \
    "sw a0, 16(sp)\n" \
    "sw a1, 20(sp)\n" \
    "sw a2, 24(sp)\n" \
    "sw a3, 28(sp)\n" \
    "sw a4, 32(sp)\n" \
    "sw a5, 36(sp)\n" \
    "sw a6, 40(sp)\n" \
    "sw a7, 44(sp)\n" \
    "sw t3, 48(sp)\n" \
    "sw t4, 52(sp)\n" \
    "sw t5, 56(sp)\n" \
    "sw t6, 60(sp)\n" \
    "frcsr t0\n" \
    "sw t0, 64(sp)\n" \
    "fsw f0, 68(sp)\n" \
    "fsw f1, 72(sp)\n" \
    "fsw f2, 76(sp)\n" \
    "fsw f3, 80(sp)\n" \
    "fsw f4, 84(sp)\n" \
    "fsw f5, 88(sp)\n" \
    "fsw f6, 92(sp)\n" \
    "fsw f7, 96(sp)\n" \
    "fsw f8, 100(sp)\n" \
    "fsw f9, 104(sp)\n" \
    "fsw f10, 108(sp)\n" \
    "fsw f11, 112(sp)\n" \
    "fsw f12, 116(sp)\n" \
    "fsw f13, 120(sp)\n" \
    "fsw f14, 124(sp)\n" \
    "fsw f15, 128(sp)\n" \
    "fsw f16, 132(sp)\n" \
    "fsw f17, 136(sp)\n" \
    "fsw f18, 140(sp)\n" \
    "fsw f19, 144(sp)\n" \
    "fsw f20, 148(sp)\n" \
    "fsw f21, 152(sp)\n" \
    "fsw f22, 156(sp)\n" \
    "fsw f23, 160(sp)\n" \
    "fsw f24, 164(sp)\n" \
    "fsw f25, 168(sp)\n" \
    "fsw f26, 172(sp)\n" \
    "fsw f27, 176(sp)\n" \
    "fsw f28, 180(sp)\n" \
    "fsw f29, 184(sp)\n" \
    "fsw f30, 188(sp)\n" \
    "fsw f31, 192(sp)\n"
#define INT_STACK_IRQ_RESTORE_ \
    "flw f0, 68(sp)\n" \
    "flw f1, 72(sp)\n" \
    "flw f2, 76(sp)\n" \
    "flw f3, 80(sp)\n" \
    "flw f4, 84(sp)\n" \
    "flw f5, 88(sp)\n" \
    "flw f6, 92(sp)\n" \
    "flw f7, 96(sp)\n" \
    "flw f8, 100(sp)\n" \
    "flw f9, 104(sp)\n" \
    "flw f10, 108(sp)\n" \
    "flw f11, 112(sp)\n" \
    "flw f12, 116(sp)\n" \
    "flw f13, 120(sp)\n" \
    "flw f14, 124(sp)\n" \
    "flw f15, 128(sp)\n" \
    "flw f16, 132(sp)\n" \
    "flw f17, 136(sp)\n" \
    "flw f18, 140(sp)\n" \
    "flw f19, 144(sp)\n" \
    "flw f20, 148(sp)\n" \
    "flw f21, 152(sp)\n" \
    "flw f22, 156(sp)\n" \
    "flw f23, 160(sp)\n" \
    "flw f24, 164(sp)\n" \
    "flw f25, 168(sp)\n" \
    "flw f26, 172(sp)\n" \
    "flw f27, 176(sp)\n" \
    "flw f28, 180(sp)\n" \
    "flw f29, 184(sp)\n" \
    "flw f30, 188(sp)\n" \
    "flw f31, 192(sp)\n" \
    "lw t0, 64(sp)\n" \
    "fscsr t0\n" \
    "lw ra, 0(sp)\n" \
    "lw t0, 4(sp)\n" \
    "lw t1, 8(sp)\n" \
    "lw t2, 12(sp)\n" \
    "lw a0, 16(sp)\n" \
    "lw a1, 20(sp)\n" \
    "lw a2, 24(sp)\n" \
    "lw a3, 28(sp)\n" \
    "lw a4, 32(sp)\n" \
    "lw a5, 36(sp)\n" \
    "lw a6, 40(sp)\n" \
    "lw a7, 44(sp)\n" \
    "lw t3, 48(sp)\n" \
    "lw t4, 52(sp)\n" \
    "lw t5, 56(sp)\n" \
    "lw t6, 60(sp)\n" \
    "addi sp, sp, 208\n"
#elif __riscv_flen == 32
#define INT_STACK_IRQ_SAVE_ \
    "addi sp, sp, -160\n" \
    "sw ra, 0(sp)\n" \
    "sw t0, 4(sp)\n" \
    "sw t1, 8(sp)\n" \
    "sw t2, 12(sp)\n" \
    "sw a0, 16(sp)\n" \
    "sw a1, 20(sp)\n" \
    "sw a2, 24(sp)\n" \
    "sw a3, 28(sp)\n" \
    "sw a4, 32(sp)\n" \
    "sw a5, 36(sp)\n" \
    "sw a6, 40(sp)\n" \
    "sw a7, 44(sp)\n" \
    "sw t3, 48(sp)\n" \
    "sw t4, 52(sp)\n" \
    "sw t5, 56(sp)\n" \
    "sw t6, 60(sp)\n" \
    "frcsr t0\n" \
    "sw t0, 64(sp)\n" \
    "fsw ft0, 68(sp)\n" \
    "fsw ft1, 72(sp)\n" \
    "fsw ft2, 76(sp)\n" \
    "fsw ft3, 80(sp)\n" \
    "fsw ft4, 84(sp)\n" \
    "fsw ft5, 88(sp)\n" \
    "fsw ft6, 92(sp)\n" \
    "fsw ft7, 96(sp)\n" \
    "fsw fa0, 100(sp)\n" \
    "fsw fa1, 104(sp)\n" \
    "fsw fa2, 108(sp)\n" \
    "fsw fa3, 112(sp)\n" \
    "fsw fa4, 116(sp)\n" \
    "fsw fa5, 120(sp)\n" \
    "fsw fa6, 124(sp)\n" \
    "fsw fa7, 128(sp)\n" \
    "fsw ft8, 132(sp)\n" \
    "fsw ft9, 136(sp)\n" \
    "fsw ft10, 140(sp)\n" \
    "fsw ft11, 144(sp)\n"
#define INT_STACK_IRQ_RESTORE_ \
    "flw ft0, 68(sp)\n" \
    "flw ft1, 72(sp)\n" \
    "flw ft2, 76(sp)\n" \
    "flw ft3, 80(sp)\n" \
    "flw ft4, 84(sp)\n" \
    "flw ft5, 88(sp)\n" \
    "flw ft6, 92(sp)\n" \
    "flw ft7, 96(sp)\n" \
    "flw fa0, 100(sp)\n" \
    "flw fa1, 104(sp)\n" \
    "flw fa2, 108(sp)\n" \
    "flw fa3, 112(sp)\n" \
    "flw fa4, 116(sp)\n" \
    "flw fa5, 120(sp)\n" \
    "flw fa6, 124(sp)\n" \
    "flw fa7, 128(sp)\n" \
    "flw ft8, 132(sp)\n" \
    "flw ft9, 136(sp)\n" \
    "flw ft10, 140(sp)\n" \
    "flw ft11, 144(sp)\n" \
    "lw t0, 64(sp)\n" \
    "fscsr t0\n" \
    "lw ra, 0(sp)\n" \
    "lw t0, 4(sp)\n" \
    "lw t1, 8(sp)\n" \
    "lw t2, 12(sp)\n" \
    "lw a0, 16(sp)\n" \
    "lw a1, 20(sp)\n" \
    "lw a2, 24(sp)\n" \
    "lw a3, 28(sp)\n" \
    "lw a4, 32(sp)\n" \
    "lw a5, 36(sp)\n" \
    "lw a6, 40(sp)\n" \
    "lw a7, 44(sp)\n" \
    "lw t3, 48(sp)\n" \
    "lw t4, 52(sp)\n" \
    "lw t5, 56(sp)\n" \
    "lw t6, 60(sp)\n" \
    "addi sp, sp, 160\n"
#else
#error "INT_STACK_IRQ_HANDLER does not save 64-bit FPU registers"
#endif
#define INT_STACK_IRQ_HANDLER(name) \
    void name(void) __attribute__((naked)); \
    void name##_body(void) __attribute__((used, noinline)); \
    void name(void) \
    { \
        __asm volatile( \
            "csrrw sp, mscratch, sp\n" \
            INT_STACK_IRQ_SAVE_ \
            "call " #name "_body\n" \
            INT_STACK_IRQ_RESTORE_ \
            "csrrw sp, mscratch, sp\n" \
            "mret\n"); \
    } \
    void name##_body(void)
#endif
/*-------------------------------------------------------------*/


/* Architecture specific optimisations. */
#ifndef configUSE_PORT_OPTIMISED_TASK_SELECTION
    #define configUSE_PORT_OPTIMISED_TASK_SELECTION    1
#endif

#if ( configUSE_PORT_OPTIMISED_TASK_SELECTION == 1 )

/* Check the configuration. */
    #if ( configMAX_PRIORITIES > 32 )
        #error "configUSE_PORT_OPTIMISED_TASK_SELECTION can only be set to 1 when configMAX_PRIORITIES is less than or equal to 32.  It is very rare that a system requires more than 10 to 15 difference priorities as tasks that share a priority will time slice."
    #endif

/* Store/clear the ready priorities in a bit map. */
    #define portRECORD_READY_PRIORITY( uxPriority, uxReadyPriorities )    ( uxReadyPriorities ) |= ( 1UL << ( uxPriority ) )
    #define portRESET_READY_PRIORITY( uxPriority, uxReadyPriorities )     ( uxReadyPriorities ) &= ~( 1UL << ( uxPriority ) )

/*-----------------------------------------------------------*/

    #define portGET_HIGHEST_PRIORITY( uxTopPriority, uxReadyPriorities )    uxTopPriority = ( 31UL - __builtin_clz( uxReadyPriorities ) )

#endif /* configUSE_PORT_OPTIMISED_TASK_SELECTION */


/*-----------------------------------------------------------*/

/* Task function macros as described on the FreeRTOS.org WEB site. These are
 * not necessary for to use this port.  They are defined so the common demo
 * files (which build with all the ports) will build. */
#define portTASK_FUNCTION_PROTO( vFunction, pvParameters )    void vFunction( void * pvParameters )
#define portTASK_FUNCTION( vFunction, pvParameters )          void vFunction( void * pvParameters )

/*-----------------------------------------------------------*/

#define portNOP()    __asm volatile ( " nop " )
#define portINLINE              __inline

#ifndef portFORCE_INLINE
    #define portFORCE_INLINE    inline __attribute__( ( always_inline ) )
#endif

#define portMEMORY_BARRIER()    __asm volatile ( "" ::: "memory" )
/*-----------------------------------------------------------*/

/* configCLINT_BASE_ADDRESS is a legacy definition that was replaced by the
 * configMTIME_BASE_ADDRESS and configMTIMECMP_BASE_ADDRESS definitions.  For
 * backward compatibility derive the newer definitions from the old if the old
 * definition is found. */
#if defined( configCLINT_BASE_ADDRESS ) && !defined( configMTIME_BASE_ADDRESS ) && ( configCLINT_BASE_ADDRESS == 0 )

/* Legacy case where configCLINT_BASE_ADDRESS was defined as 0 to indicate
 * there was no CLINT.  Equivalent now is to set the MTIME and MTIMECMP
 * addresses to 0. */
    #define configMTIME_BASE_ADDRESS       ( 0 )
    #define configMTIMECMP_BASE_ADDRESS    ( 0 )
#elif defined( configCLINT_BASE_ADDRESS ) && !defined( configMTIME_BASE_ADDRESS )

/* Legacy case where configCLINT_BASE_ADDRESS was set to the base address of
 * the CLINT.  Equivalent now is to derive the MTIME and MTIMECMP addresses
 * from the CLINT address. */
    #define configMTIME_BASE_ADDRESS       ( ( configCLINT_BASE_ADDRESS ) + 0xBFF8UL )
    #define configMTIMECMP_BASE_ADDRESS    ( ( configCLINT_BASE_ADDRESS ) + 0x4000UL )
#elif !defined( configMTIME_BASE_ADDRESS ) || !defined( configMTIMECMP_BASE_ADDRESS )
    #error "configMTIME_BASE_ADDRESS and configMTIMECMP_BASE_ADDRESS must be defined in FreeRTOSConfig.h.  Set them to zero if there is no MTIME (machine time) clock.  See www.FreeRTOS.org/Using-FreeRTOS-on-RISC-V.html"
#endif /* if defined( configCLINT_BASE_ADDRESS ) && !defined( configMTIME_BASE_ADDRESS ) && ( configCLINT_BASE_ADDRESS == 0 ) */

/* *INDENT-OFF* */
#ifdef __cplusplus
    }
#endif
/* *INDENT-ON* */

#endif /* PORTMACRO_H */
