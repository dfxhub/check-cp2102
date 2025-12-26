/*
   check cp2102 for counterfeit/fake

   info sources:
     https://mailweb.openeuler.org/archives/list/kernel@openeuler.org/message/36YA67CP7XRR62VLLYBRVPEDMYIKEWER/
     https://hackaday.com/2017/08/14/hands-on-with-the-shacamp-2017-badge/#comment-3903376

   under cygwin:
      use zadig to set winusb driver instead of silabser
      compile gcc -o check check.c -lusb-1.0
*/

#include <libusb-1.0/libusb.h>
#include <stdio.h>

#define CP210X_VENDOR_SPECIFIC 0xff
#define REQTYPE_DEVICE_TO_HOST 0xc0
#define CP210X_GET_PARTNUM 0x370B

#define VENDOR_ID 0x10C4
#define PRODUCT_ID 0xEA60

static struct libusb_device_handle *devh = NULL;
char buf[2];

int main(void) {

	libusb_init(NULL);
	libusb_set_debug(NULL, 3);
	devh = libusb_open_device_with_vid_pid(NULL, VENDOR_ID, PRODUCT_ID);
	if (!devh) {
		printf("Error opening device.\n");
		libusb_exit(NULL);
		return 0;
	}
	libusb_detach_kernel_driver(devh, 0);
	if (libusb_claim_interface(devh, 0) < 0) {
		printf("Error claming device.\n");
		libusb_exit(NULL);
		return 0;
	}

	int status = libusb_control_transfer(
		devh,
		REQTYPE_DEVICE_TO_HOST,
		CP210X_VENDOR_SPECIFIC,
		CP210X_GET_PARTNUM,
		0,
		buf,
		2,
		100
	);

	printf("Status: %d %s\n", status, (status == 1 ? "(counterfeit fake chip)" : "(original chip)"));
	printf("Result: 0x%02x 0x%02x\n", buf[0], buf[1]);

	libusb_release_interface(devh, 0);
	if (devh)
		libusb_close(devh);
	libusb_exit(NULL);

	return 0;
}

