#include <gpiod.h>
#include <stdio.h>
#include <unistd.h>

#ifndef CONSUMER
#define CONSUMER "consumer"
#endif

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <gpio-device> [assert-boot0]\n", argv[0]);
        return 1;
    }

    int assert_boot0 = (argc > 2) ? 1 : 0;

    char *chipname = argv[1];
    unsigned int line_boot0_num = 2; // CP210x GPIO.2 -> BOOT0
    unsigned int line_nrst_num = 3;  // CP210x GPIO.3 -> NRST
    struct gpiod_chip *chip;
    struct gpiod_line *line_boot0;
    struct gpiod_line *line_nrst;
    int ret;

    chip = gpiod_chip_open_by_name(chipname);
    if (!chip) {
        perror("open chip failed\n");
        goto end;
    }

    line_boot0 = gpiod_chip_get_line(chip, line_boot0_num);
    if (!line_boot0) {
        perror("get line failed\n");
        goto close_chip;
    }

    line_nrst = gpiod_chip_get_line(chip, line_nrst_num);
    if (!line_nrst) {
        perror("get line failed\n");
        goto close_chip;
    }

    ret = gpiod_line_request_output(line_boot0, CONSUMER, assert_boot0);
    if (ret < 0) {
        perror("request line as output failed\n");
        goto release_line;
    }

    ret = gpiod_line_request_output(line_nrst, CONSUMER, 0);
    if (ret < 0) {
        perror("request line as output failed\n");
        goto release_line;
    }

    ret = gpiod_line_set_value(line_nrst, 1);
    if (ret < 0) {
        perror("set line output failed\n");
        goto release_line;
    }

    ret = gpiod_line_set_value(line_boot0, 0);
    if (ret < 0) {
        perror("set line output failed\n");
        goto release_line;
    }

release_line:
    gpiod_line_release(line_nrst);
    gpiod_line_release(line_boot0);
close_chip:
    gpiod_chip_close(chip);
end:
    return 0;
}
