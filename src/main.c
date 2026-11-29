#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>


#define LED_STACK_SIZE 1024
#define LED_PRIORITY   7

static const struct gpio_dt_spec led_yesil = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
static const struct gpio_dt_spec led_kirmizi = GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios);


static void led_thread(void *p1, void *p2, void *p3);
static void printInfo(k_tid_t tid);


 //K_THREAD_DEFINE (statik)                                 
K_THREAD_DEFINE(yesil_tid, LED_STACK_SIZE, led_thread,
				(void *)&led_yesil, (void *)500, NULL,
				LED_PRIORITY, 0, 0);


// k_thread_create (dinamik / runtime)               
K_THREAD_STACK_DEFINE(kirmizi_stack, LED_STACK_SIZE);
static struct k_thread kirmizi_thread;
static k_tid_t kirmizi_tid;

int main(void)
{
	printk("LED threadleri baslatiliyor...\n");

	kirmizi_tid = k_thread_create(&kirmizi_thread,
					      kirmizi_stack,
					      K_THREAD_STACK_SIZEOF(kirmizi_stack),
					      led_thread,
					      (void *)&led_kirmizi, (void *)200, NULL,
					      LED_PRIORITY, 0, K_NO_WAIT);

	k_thread_name_set(kirmizi_tid, "kirmizi_led");

	while (1)
	{
		k_msleep(5000);

		printk("\n========== Thread bilgileri ==========\n");
		printInfo(yesil_tid);
		printInfo(kirmizi_tid);
		printInfo(k_current_get()); /* main'in kendi handle'i */
	}

	return 0;
}

static void led_thread(void *p1, void *p2, void *p3)
{
	const struct gpio_dt_spec *led = p1;
	int periyot_ms = (int)(intptr_t)p2;

	ARG_UNUSED(p3);

	if (!gpio_is_ready_dt(led))
	{
		return;
	}

	if (gpio_pin_configure_dt(led, GPIO_OUTPUT_INACTIVE) < 0)
	{
		return;
	}

	while (1)
	{
		printk("LED %s toggleniyor...\n",k_thread_name_get(k_current_get()));

		gpio_pin_toggle_dt(led);
		k_msleep(periyot_ms);
	}
}

static void printInfo(k_tid_t tid)
{
	char durum[32];
	size_t bos_stack = 0;
	k_thread_runtime_stats_t stats;

	/* Stack bilgisi bir fonksiyon degil, thread yapisinin icindeki bir alan */
	uintptr_t stack_bas = tid->stack_info.start;
	size_t stack_boyut = tid->stack_info.size;
	uintptr_t stack_son = stack_bas + stack_boyut;

	printk("--- %s ---\n", k_thread_name_get(tid));
	printk("  Handle (ID)  : %p\n", tid);
	printk("  Oncelik      : %d\n", k_thread_priority_get(tid));
	printk("  Durum        : %s\n", k_thread_state_str(tid, durum, sizeof(durum)));
	printk("  Stack        : %p - %p (%zu byte)\n",
	       (void *)stack_bas, (void *)stack_son, stack_boyut);

	if (k_thread_stack_space_get(tid, &bos_stack) == 0)
	{
		printk("  Stack kullanim: %zu / %zu byte (bos: %zu)\n",
		       stack_boyut - bos_stack, stack_boyut, bos_stack);
	}

	if (k_thread_runtime_stats_get(tid, &stats) == 0)
	{
		printk("  CPU suresi   : %u us\n",
		       (uint32_t)k_cyc_to_us_floor64(stats.execution_cycles));
	}
}