#include "uart.h"
#include <util/delay.h>

/* Send one request and wait up to about 100 ms for a matching ACK.
   One outstanding command at a time. Return 1 on success. */
static unsigned char send_and_confirm(unsigned char command)
{
  unsigned char elapsed;
  // Discard any stale bytes before issuing a new request.
  while (UCSR0A & (1 << RXC0))
  {
    (void)UDR0;
  }
  uart_send(command);
  for (elapsed = 0; elapsed < 100; elapsed++)
  {
    if (UCSR0A & (1 << RXC0))
    {
      unsigned char status = UCSR0A; // Read error flags first.
      unsigned char reply = UDR0;
      if (!(status & ((1 << FE0) | (1 << DOR0) | (1 << UPE0))) && reply == command)
        return 1;
    }
    _delay_ms(1);
  }
  return 0;
}

int main(void)
{
  unsigned char requested = '0';
  unsigned char confirmed = '0';
  DDRD &= ~(1 << PD2);             // D2 input: button to GND.
  PORTD |= (1 << PD2);             // Internal pull-up.
  DDRB |= (1 << PB5) | (1 << PB1); // D13 mirror, D9 error.
  PORTB &= ~((1 << PB5) | (1 << PB1));
  uart_init();

  while (1)
  {
    if (!(PIND & (1 << PD2)))
    {
      _delay_ms(25);
      if (!(PIND & (1 << PD2)))
      {
        // Toggle the requested state on every button press.
        if (requested == '0')
          requested = '1';
        else
          requested = '0';

        unsigned char command = requested;
        if (send_and_confirm(command))
        {
          confirmed = command;
          PORTB &= ~(1 << PB1); // Clear error.
          if (confirmed == '1')
            PORTB |= (1 << PB5);
          else
            PORTB &= ~(1 << PB5);
        }
        else
        {
          PORTB |= (1 << PB1); // ACK missing or invalid.
        }
        // One command per press; wait for a stable release.
        do
        {
          while (!(PIND & (1 << PD2)))
          {
          }
          _delay_ms(25);
        } while (!(PIND & (1 << PD2)));
      }
    }
  }
}
