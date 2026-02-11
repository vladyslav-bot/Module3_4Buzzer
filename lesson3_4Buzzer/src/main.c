#include "driver/ledc.h"
#include "esp_timer.h"

#define BUZZER_PIN 4
#define TICK_MS 50
#define DUTY 512

int melody_freq[] = {1000, 1500, 2000, 0, 2000, 1500, 1200};
int melody_ticks[] = {4, 4, 4, 2, 4, 4, 6};
int melody_len = 7;

// ----- стан плеєра -----
int note_index = 0;
int tick_counter = 0;

// ----- PWM init -----
void pwm_init()
{
    ledc_timer_config_t t = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = LEDC_TIMER_0,
        .duty_resolution = LEDC_TIMER_10_BIT,
        .freq_hz = 1000,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ledc_timer_config(&t);

    ledc_channel_config_t c = {
        .gpio_num = BUZZER_PIN,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0
    };
    ledc_channel_config(&c);
}

// ----- змінюємо ноту -----
void buzzer_set(int freq)
{
    if (freq == 0) {
        ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
        ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
        return;
    }

    ledc_timer_config_t t = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = LEDC_TIMER_0,
        .duty_resolution = LEDC_TIMER_10_BIT,
        .freq_hz = freq,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ledc_timer_config(&t);

    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, DUTY);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
}

// ----- callback кожні 50мс -----
void timer_cb(void *arg)
{
    tick_counter++;

    if (tick_counter >= melody_ticks[note_index]) {
        tick_counter = 0;
        note_index++;
        if (note_index >= melody_len) {
            note_index = 0; // граємо по колу
        }
        buzzer_set(melody_freq[note_index]);
    }
}

void app_main(void)
{
    pwm_init();

    buzzer_set(melody_freq[0]);

    esp_timer_create_args_t t_args = {
        .callback = timer_cb,
        .name = "buzzer_timer"
    };
    esp_timer_handle_t timer;
    esp_timer_create(&t_args, &timer);
    esp_timer_start_periodic(timer, TICK_MS * 1000);

    while (1) {
        // нічого не блокуємо
    }
}
