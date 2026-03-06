#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>

#include <linux/device.h>


char output_string[50]="Who is my hero? It's me in ten years\n";


static ssize_t drv_read(struct file *filp, char *buf, size_t count, loff_t *ppos)
{
	printk("<1>EXAMPLE: read  (size=%d)\n" ,strlen(output_string));
	if(_copy_to_user(buf, output_string, strlen(output_string))!=0)
	{
		printk("output error!!\n");
	}
	return strlen(output_string);
 
}

static ssize_t drv_write(struct file *filp, const char *buf, size_t count, loff_t *ppos)
{
  	size_t pos;
  	uint8_t byte;
  	printk("<1>EXAMPLE: write  (size=%d)\n" ,count);
	for( pos = 0; pos < count; ++pos)
	{
		if(_copy_from_user(&byte, buf + pos, 1)!=0)  break;
       		printk("<1>EXAMPLE: write  (buf[%d] = %c)\n",pos ,(unsigned)byte);
	}  
 	return pos;
}

long drv_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
    
	int i,j;
	char c; 
    	
	printk("<1>EXAMPLE: device ioctl\n");
	if(cmd==1)
	{	
		for(i=0, j = strlen(output_string)-1; i<j; i++, j--){
		c = output_string[i]; output_string[i]=output_string[j]; output_string[j]=c;}
	}
    	return 0;
}

static int drv_open(struct inode *inode, struct file *filp)
{
   	printk("Device open\n");
   	return 0;
}
static int drv_release(struct inode *inode, struct file *filp)
{
   	printk("Device close\n");
    	return 0;
}
struct file_operations drv_fops =
{
   	.read =           drv_read,
   	.write =          drv_write,
   	.unlocked_ioctl =          drv_ioctl,
   	.open =            drv_open,
   	.release =        drv_release,
};


#define MAJOR_NUM 60
#define MODULE_NAME "DEMO"

static int demo_init(void)
{
   
   	if (register_chrdev(MAJOR_NUM, "demo", &drv_fops) < 0)
	{
      		printk("<1>%s: can't get major %d\n", MODULE_NAME, MAJOR_NUM);
      		return (-EBUSY);
   	}
   	printk("<1>%s: started\n", MODULE_NAME);
   	return 0;
}

static void demo_exit(void)
{
   	unregister_chrdev(MAJOR_NUM, "demo");
   	printk("<1>%s: removed\n", MODULE_NAME);
}

module_init(demo_init);
module_exit(demo_exit);

