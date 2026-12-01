#ifndef UART_H
#define UART_H

#include <avr/io.h>

/* PlatformIO normally defines F_CPU from board_build.f_cpu. */
#ifndef F_CPU
#define F_CPU 16000000UL
#endif
#define BAUD 9600UL
/* Normal asynchronous mode, U2X0 = 0. For 16 MHz/9600: 103. */
#define UBRR_VALUE ((F_CPU / (16UL * BAUD)) - 1)

static inline void uart_init(void)
{
    UCSR0B = 0; // Disable RX/TX while configuring.
    UCSR0A = 0; // Normal speed; no multiprocessor mode.
    UBRR0H = (unsigned char)(UBRR_VALUE >> 8);
    UBRR0L = (unsigned char)UBRR_VALUE;
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); // Async, 8N1.
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);   // Enable RX/TX.
}

static inline void uart_send(unsigned char data)
{
    while (!(UCSR0A & (1 << UDRE0)))
    {
    }
    UDR0 = data;
}

static inline unsigned char uart_receive(void)
{
    while (!(UCSR0A & (1 << RXC0)))
    {
    }
    return UDR0; // Read consumes the oldest unread byte.
}

static inline void uart_send_text(const char *text)
{
    while (*text != '\0')
    {
        uart_send(*text);
        text++;
    }
}

#endif
