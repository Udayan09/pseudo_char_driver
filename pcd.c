#include <linux/module.h>
#include <linux/fs.h> 
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/kdev_t.h>

#undef pr_fmt
#define pr_fmt(fmt) "%s: "fmt,__func__

#define DEV_MEM_SIZE 512


/*Pseudo Device Memory*/
char device_buffer[DEV_MEM_SIZE];

/*Device variable that holds the device numbers*/
dev_t device_number;

/*Cdev Var*/
struct cdev pcd_cdev;

/*Sysfs Class*/
struct class *class_pcd;

/*Sysfs device*/
struct device *device_pcd;


/*FILE OPERATIONS*/
int pcd_open(struct inode *inode, struct file *file){
    return 0;
}

int pcd_release(struct inode *inode, struct file *file){
    return 0;
}

ssize_t pcd_read(struct file *filp, char __user *buff, size_t count, loff_t *f_pos){
    return 0;
}

ssize_t pcd_write(struct file *filp, const char __user *buff, size_t count, loff_t *f_pos){
    return 0;
}

loff_t pcd_lseek (struct file *filp, loff_t off, int whence){
    return 0;
}

/*Fops for driver*/
struct file_operations pcd_fops =
{
    .open = pcd_open,
    .release = pcd_release,
    .read = pcd_read,
    .write = pcd_write,
    .llseek = pcd_lseek,
    .owner = THIS_MODULE
};


static int __init pcd_driver_init(void){
    
    /*1. Dynamic device number allocation*/
    alloc_chrdev_region(&device_number, 0, 1, "pcd_devices");

    pr_info("Device number created. Major: %d, Minor: %d\n", MAJOR(device_number), MINOR(device_number));

    /*2. Initialize the cdev structure with fops*/
    cdev_init(&pcd_cdev, &pcd_fops);
    pcd_cdev.owner = THIS_MODULE;

    /*3. Register CDEV struct (device) with VFS*/
    cdev_add(&pcd_cdev, device_number, 1);
    

    /*4. Create device class under sys/class/<class_name> */
    class_pcd = class_create("pcd_class");

    /*5. Dev creation in sysfs*/
    device_create(class_pcd, NULL, device_number, NULL, "pcd");

    pr_info("PCD Init\n");

    return 0;
}


static void __exit pcd_driver_exit(void){

    device_destroy(class_pcd, device_number);
    class_destroy(class_pcd);
    cdev_del(&pcd_cdev);
    unregister_chrdev_region(device_number, 1);


    pr_info("PCD Exit\n");
}

module_init(pcd_driver_init);
module_exit(pcd_driver_exit);


MODULE_LICENSE("GPL");
MODULE_AUTHOR("UDAYAN");
MODULE_DESCRIPTION("Pseudo");
MODULE_INFO(board, "BeagbleBoneBlack");
