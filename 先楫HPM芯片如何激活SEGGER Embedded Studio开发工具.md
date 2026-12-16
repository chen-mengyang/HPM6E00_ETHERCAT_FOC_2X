先楫HPM芯片如何激活SEGGER Embedded Studio开发工具  
以下内容转载自  
【先楫HPM5361EVK开发板试用体验】-03-如何激活SEGGER Embedded Studio开发工具 - 先楫半导体HPMicro - 电子技术论坛  - 广受欢迎的专业电子论坛!  
前段时间也是有不少的朋友在问我如何激活SEGGER Embedded Studio，我开始的时候还没有在意，然后这李来做一下说说明，单独写一个帖子做说明如何激活SEGGER Embedded Stu   
我们需要按照以下步骤做进行：  
1：安装SEGGER Embedded Studio  
2：申请SEGGER Embedded Studio 秘钥  
3：根据申请的秘钥，破解SEGGER Embedded Studio。  
说起来步骤还是很简单，但是有的操作起来就不是那么回事了。  
  
申请秘钥：  
我们通过一下网站申请SEGGER Embedded Studio的秘钥。使用期限为1年，大家可以放心使用。  
网址为https://license.segger.com/hpmicro.cgi  
首先我们查看我们的MAC地址：这里就直接打开网络管理器里面查找自己的MAC就行。  
![image](docs/images/segger-activate-01.jpg)
  
点开之后，需要注意：  
1：尽量使用英文或者拼音  
2：MAC地址需要去掉横岗否则会出现以下失败的原因。  
3：使用的MAC尽量是你们的有线网卡的MAC地址。  
![image](docs/images/segger-activate-02.jpg)
完成这个之后我们就可以申请到Liscence了，只需要等邮件，一般情况下，五分钟以内你会收到邮件。  
收到邮件之后，我们会收到以LicRISCV_xxxxxx开头的一串字符我们先做复制，然后打开SEGGER Embedded Studio。  
找到 ：Tools->Liscense Magement……，如下图所示  
![image](docs/images/segger-activate-03.jpg)
选择新窗口的 ：Activate SEGGER Embedded studio选项  
![image](docs/images/segger-activate-04.jpg)
然后在对话框内输入刚刚复制的Liscence，如下图：  
![image](docs/images/segger-activate-05.jpg)
点击Install Liscense，就可以完成SEGGER Embedded Studio的注册了。  
注册成功之后，会有这个界面，说明你当前Liscense的戒指日期以及你的MAC地址。  
![image](docs/images/segger-activate-06.jpg)
我们打开SEGGER Embedded Studio的时候，也会在最上面显示你是否注册，注册成功的会显示，Liscense to xxxx-xxxx  
![image](docs/images/segger-activate-07.jpg)
  