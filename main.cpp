#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

void task1_color_detect() {
    // 读取图二
    Mat img = imread("img2.jpg");
    if (img.empty()) { cout << "img2.jpg" << endl; return; }

    // TODO: 在这里写任务一的代码
    // 1. 转 HSV
    Mat hsv;
    cvtColor(img,hsv,COLOR_BGR2HSV);
    // 2. 用 inRange 提取蓝色和红色 (!!红色有两个区间)
    Mat mask_blue,mask_red1,mask_red2,mask_red;
    Scalar lower_blue(100,100,100);
    Scalar upper_blue(124,255,255);
    inRange(hsv,lower_blue,upper_blue,mask_blue);

    Scalar lower_red1(0,100,100);
    Scalar upper_red1(10,255,255);
    inRange(hsv,lower_red1,upper_red1,mask_red1);

    Scalar lower_red2(160,100,100);
    Scalar upper_red2(180,255,255);
    inRange(hsv,lower_red2,upper_red2,mask_red2);

    bitwise_or(mask_red1,mask_red2,mask_red);

    imshow("Original",img);
    imshow("Blue Mask",mask_blue);
    imshow("Red Mask",mask_red);
    // 3. 找轮廓，画框 (黄框画蓝色，绿框画红色)
    vector<vector<Point>> contours_blue;
    vector<vector<Point>> contours_red;
    vector<Vec4i> hierarchy;

    findContours(mask_blue,contours_blue,hierarchy,cv::RETR_EXTERNAL,cv::CHAIN_APPROX_SIMPLE);
    for(size_t i = 0;i < contours_blue.size();i++) {
        if (contourArea(contours_blue[i]) < 100) continue;
        RotatedRect rect = minAreaRect(contours_blue[i]);
        Point2f points[4];
        rect.points(points);

        for(int j = 0;j < 4;j++){
            line(img,points[j],points[(j+1)%4],Scalar(0,255,255),2);
        }
    }

    findContours(mask_red,contours_red,hierarchy,cv::RETR_EXTERNAL,cv::CHAIN_APPROX_SIMPLE);
    for(size_t i = 0;i < contours_red.size();i++){
        if(contourArea(contours_red[i]) < 100) continue;
        RotatedRect rect = minAreaRect(contours_red[i]);
        Point2f points[4];
        rect.points(points);

        for(int j = 0;j < 4;j++){
            line(img,points[j],points[(j+1)%4],Scalar(0,255,0),2);
        }
    }
    // 4. imwrite 保存结果
    imwrite("result_task1.jpg",img);
    imshow("Blue Mask",mask_blue);
    imshow("Red Mask",mask_red);
    imshow("Task 1 - Color Detect", img);
    waitKey(0);
}

void task2_armor_detect() {
    // 读取图三
    Mat img = imread("img3.jpg");
    if (img.empty()) { cout << "img3.jpg" << endl; return; }

    // TODO: 在这里写任务二的代码
    // 1. 转灰度图
    Mat gray;
    cvtColor(img,gray,COLOR_BGR2GRAY);
    //imshow("Original Task2",img);
    //imshow("Gray Task2",gray);
    // 2. 二值化 (threshold)
    Mat binary;
    threshold(gray,binary,150,255,THRESH_BINARY);
    //imshow("Binary Task2",binary);
    // 3. 形态学操作 (开闭运算) 去除噪点
    Mat kernel = getStructuringElement(MORPH_RECT,Size(3,3));
    morphologyEx(binary,binary,MORPH_OPEN,kernel);
    // 4. 找轮廓 (findContours)
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(binary,contours,hierarchy,cv::RETR_EXTERNAL,cv::CHAIN_APPROX_SIMPLE);
    // 5. 遍历轮廓，利用面积和宽高比筛选出灯条后画框
    for(size_t i = 0;i < contours.size();i++){
        RotatedRect rect = minAreaRect(contours[i]);
        float width = rect.size.width;
        float height = rect.size.height;
        if(width*height < 50) continue;
        float ratio = min(width,height)/max(width,height);
        if(ratio > 0.1 && ratio < 0.4){
            Point2f points[4];
            rect.points(points);
            for(int j = 0;j < 4;j++){
                line(img,points[j],points[(j+1)%4],Scalar(0,255,0),2);
            }
        }
    }
    // 6. 保存结果
    imwrite("result_task2.jpg",img);
    //imwrite("Task 2 - Armor Detect", img);
    waitKey(0);
}

int main() {
    cout << "开始执行任务一..." << endl;
    task1_color_detect();
    
    cout << "开始执行任务二..." << endl;
    task2_armor_detect();

    return 0;
}