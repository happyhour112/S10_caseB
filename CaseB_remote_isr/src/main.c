#include "uart.h"
#include <avr/interrupt.h>
#include <util/delay.h>

/* One-byte request/ACK, human-paced. Never block inside the ISR. */
ISR(USART_RX_vect)
{
  unsigned char status = UCSR0A;
  unsigned char command = UDR0;
  if (status & ((1 << FE0) | (1 << DOR0) | (1 << UPE0)))
    return; // Invalid reception: no acknowledgement.
  if (command == '1')
    PORTB |= (1 << PB0); // Remote LED ON.
  else if (command == '0')
    PORTB &= ~(1 << PB0); // Remote LED OFF.
  else
    return;

  // An ACK is queued only if the TX buffer is ready.
  // The controller waits for one ACK before sending another command.
  if (UCSR0A & (1 << UDRE0))
    UDR0 = command;
}

int main(void)
{
  DDRB |= (1 << PB0) | (1 << PB5); // D8 remote, D13 heartbeat.
  PORTB &= ~((1 << PB0) | (1 << PB5));
  uart_init();
  UCSR0B |= (1 << RXCIE0); // Local RX interrupt enable.
  sei();                   // Global interrupt enable.

  while (1)
  {
    _delay_ms(250);    // Deliberately blocking foreground task.
    PINB = (1 << PB5); // AVR write-one-to-toggle: D13 only.
  }
}
