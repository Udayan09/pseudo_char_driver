#include <linux/module.h>
#include <linux/fs.h> 

#define DEV_MEM_SIZE 512

char device_buffer[DEV_MEM_SIZE];

dev_t device_number;


static int __init pcd_driver_init(void){
    
    /*1. Dynamic device number allocation*/
    alloc_chrdev_region(&device_number, 0, 1, "pcd");

    pr_info("PCD Init\n");

    return 0;
}


static void __exit pcd_driver_exit(void){
    pr_info("PCD Exit\n");
}

module_init(pcd_driver_init);
module_exit(pcd_driver_exit);


MODULE_LICENSE("GPL");
MODULE_AUTHOR("UDAYAN");
MODULE_DESCRIPTION("Pseudo");
MODULE_INFO(board, "BeagbleBoneBlack");
