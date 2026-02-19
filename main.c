#include <linux/module.h>

#define DEV_MEM_SIZE 512

char device_buffer[DEV_MEM_SIZE];

dev_t device_number;


static int __init pcd_driver_init(void){

    
    return 0;
}


static void __exit pcd_driver_exit(void){

}

module_init(pcd_driver_init);
module_exit(pcd_driver_exit);


MODULE_LICENSE("GPL");
MODULE_AUTHOR("UDAYAN");
MODULE_DESCRIPTION("Pseudo");
MODULE_INFO(board, "BeagbleBoneBlack");
