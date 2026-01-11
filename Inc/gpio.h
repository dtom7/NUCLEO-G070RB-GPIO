#ifndef GPIO_H_
#define GPIO_H_

#include <stdint.h>

void led_init(void);
void led_on(void);
void led_off(void);

void button_init(void);

#endif /* GPIO_H_ */
