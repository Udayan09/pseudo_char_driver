#include <linux/module.h>
#include <linux/fs.h> 
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/kdev_t.h>

#undef pr_fmt
#define pr_fmt(fmt) "%s: "fmt,__func__

#define PCD_NAME        "pcd"
#define PCD_CLASS       "pcd_class"
#define DEV_MEM_SIZE 512



struct pcd_dev{
    char buffer[DEV_MEM_SIZE];       //Device Memory
    struct cdev pcd_cdev;           //pcd cdev
};



/*Global Variables*/

/*Device variable that holds the device numbers*/
static dev_t device_number;

/*Sysfs Class*/
static struct class *class_pcd;

/*Sysfs device*/
static struct device *device_pcd;

/*PCD device*/
static struct pcd_dev pcd_device;


/*FILE OPERATIONS*/
int pcd_open(struct inode *inode, struct file *file){
    return 0;
}

int pcd_release(struct inode *inode, struct file *file){
    return 0;
}

ssize_t pcd_read(struct file *filp, char __user *buff, size_t count, loff_t *f_pos){
    
    if ((*f_pos + count ) > DEV_MEM_SIZE)
        count = DEV_MEM_SIZE - *f_pos;
    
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
    
    int ret;        //For error handling


    /*1. Dynamic device number allocation*/
    ret = alloc_chrdev_region(&device_number, 0, 1, "pcd_devices");

    if (ret < 0)        //ret under 0 -> Failed allocation
        return ret;

    pr_info("Device number created. Major: %d, Minor: %d\n", MAJOR(device_number), MINOR(device_number));

    /*2. Initialize the cdev structure with fops*/
    cdev_init(&pcd_device.pcd_cdev, &pcd_fops);
    pcd_device.pcd_cdev.owner = THIS_MODULE;

    /*3. Register CDEV struct (device) with VFS*/
    ret = cdev_add(&pcd_device.pcd_cdev, device_number, 1);
    if (ret)
        goto err_cleanup;

    /*4. Create device class under sys/class/<class_name> */
    class_pcd = class_create("pcd_class");
    if (IS_ERR(class_pcd)){
        ret = PTR_ERR(class_pcd);
        goto err_unregister;
    }

    /*5. Dev creation in sysfs*/
    device_create(class_pcd, NULL, device_number, NULL, "pcd");

    pr_info("PCD Init\n");

    return 0;

    err_cleanup:
        device_destroy(class_pcd, device_number);
        class_destroy(class_pcd);
        cdev_del(&pcd_device.pcd_cdev);

    err_unregister:
        unregister_chrdev_region(device_number, 1);
        return ret;
        
}


static void __exit pcd_driver_exit(void){

    device_destroy(class_pcd, device_number);
    class_destroy(class_pcd);
    cdev_del(&pcd_device.pcd_cdev);
    unregister_chrdev_region(device_number, 1);


    pr_info("PCD Exit\n");
}

module_init(pcd_driver_init);
module_exit(pcd_driver_exit);


MODULE_LICENSE("GPL");
MODULE_AUTHOR("UDAYAN");
MODULE_DESCRIPTION("Pseudo");
MODULE_INFO(board, "BeagbleBoneBlack");
