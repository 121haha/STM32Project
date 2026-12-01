#include "html.h"
/*html相关数据*/
char http_buff[1024];

char http_start[] = 		"HTTP/1.1 200 OK\r\n";
//
const char http_html[]  = {
		"<html>"
		"<head>"
			"<title>四足机器人控制系统</title>"														//设置网页标题
			"<style>.ctrl {width: 50px;height: 50px;}</style>"										//设置按钮大小
			"<meta http-equiv=\"content-type\" content=\"text/html;charset=gb2312\" />"				//设置GB2312编码格式
			"<link rel=\"icon\" href=\"data:;base64,=\">"											//屏蔽请求favicon.ico图标
		"</heaed>"
		"<body>"
		"<div style=\"text-align:center\">"															
			"<font size=7 >四足机器人控制系统</font><br/>"																												//定义一个图片标签
		"</div>"	
		"<div id=\"main\" style=\"width:100%;\">"
		
			"<div id=\"left\" style=\"width:40%;float:left;text-align:center;\">"
				"<form method=\"post\" align=\"center\" target=\"nm_iframe\">"							//定义一个表单
					"<input class=\"ctrl\" name=\"sayhello\" type=\"submit\" value=\"打招呼\"><br/>"
					"<input class=\"ctrl\" name=\"pushup\" type=\"submit\" value=\"俯卧撑\">"
					"<input class=\"ctrl\" name=\"bodystop\" type=\"submit\" value=\"停止\">"
					"<input class=\"ctrl\" name=\"turnright\" type=\"submit\" value=\"右转\"><br/>"
					"<input class=\"ctrl\" name=\"turnleft\" type=\"submit\" value=\"左转\">"
					"<input class=\"ctrl\" name=\"backward\" type=\"submit\" value=\"后退\">"
					"<input class=\"ctrl\" name=\"goon\" type=\"submit\" value=\"前进\"><br/>"
					"<input class=\"ctrl\" name=\"twist\" type=\"submit\" value=\"扭动\">"
					"<input class=\"ctrl\" name=\"peristalsis\" type=\"submit\" value=\"蠕动\">"
					"<input class=\"ctrl\" name=\"jump\" type=\"submit\" value=\"跳动\"><br/>"
				"</form>"
				"<iframe id=\"id_iframe\" name=\"nm_iframe\" style=\"display:none;\"></iframe>"			//设置点击按钮后不跳转页面
			"</div>"
		"</div>"
		"</body>"
	"</html>"
};
