#include <stdbool.h>
#include <stm8s.h>
#include "main.h"
#include "milis.h" 
//#include "delay.h"
//#include "uart1.h"
//#include <stdio.h>


void init(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);      // taktovani MCU na 16MHz
    init_milis();
    //init_uart1();

    GPIOINIT(L1, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIOINIT(L2, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIOINIT(L3, GPIO_MODE_OUT_PP_LOW_SLOW); 

    GPIOINIT(S_SW, GPIO_MODE_IN_PU_NO_IT); 
    GPIOINIT(S_PLUS, GPIO_MODE_IN_PU_NO_IT);  
    GPIOINIT(S_MINUS, GPIO_MODE_IN_PU_NO_IT); 
    
    //DEFINOVANI MAKER -->MAIN.H

}


int main(void)
{
  
    uint32_t time1 = 0; 
    uint32_t time2 = 0;
    uint32_t time3 = 0; 
    //setovani casu 
    uint16_t l1_period = 300; 
    uint16_t l2_period = 500; 
    uint16_t l3_period = 700;
    //definovani promenych -->periody 
    bool s_sw_state; 
    bool s_plus_state; 
    bool s_minus_state; 
    //definovani promeny -->tlacitka 
    uint32_t time_switches = 0; 
    //definovani casovani tlacitka 
    int16_t * led_pointer = & l1_period; 
    //ukazatel na jednu s led 1-3



    init();

    while (1) {
        if (milis() - time1 > l1_period ) {
            time1 = milis(); 
            REVERSE(L1);
        }

        if (milis() - time2 > l2_period ) {
            
            time2 = milis(); 
            REVERSE(L2);
        } 

        if (milis() - time3 > l3_period ) {
            time3 = milis(); 
            REVERSE(L3); 
        }

        if (milis() - time_switches > 22) {
            time_switches = milis();
            
            if (PUSH(S_SW) && ! s_sw_state){ 
                //prepnu ukazatel na led 
                if (led_pointer == &l1_period) 
                    led_pointer = &l2_period; 
                if (led_pointer == &l2_period) 
                    led_pointer = &l3_period; 
                if (led_pointer == &l3_period) 
                    led_pointer = &l1_period;
            } 
            s_sw_state = PUSH(S_SW); 
            if(PUSH(S_PLUS) && ! s_plus_state) { 
                //snizim periodu 
                *led_pointer -= 50;
            }
            s_plus_state = PUSH(S_PLUS);  
             if(PUSH(S_MINUS) && ! s_minus_state) { 
                //zvysim periodu 
                *led_pointer += 50;
            }
            s_minus_state = PUSH(S_MINUS);
        }
    }
}
