#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

void getContour(Mat frame,Mat mask){
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    
    
    findContours(mask,contours,hierarchy,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
    vector<vector<Point>> conPoly(contours.size());
    vector<Rect> boundRect(contours.size());
    for(int i=0;i<contours.size();i++){
        if(contourArea(contours[i])>=200){
            
            approxPolyDP(contours[i],conPoly[i],2,true);//拟合
            drawContours(frame,conPoly,i,Scalar(255,0,255),2);
            boundRect[i]=boundingRect(conPoly[i]);
            rectangle(frame,boundRect[i].tl(),boundRect[i].br(),Scalar(0,255,255),3);
        }
    }
        
}

int main(){
    Mat frame=imread("3.jpg");
    Mat frame_HSV,frame_gray,frame_blur,blueMask,redMask;
    Mat frame_canny,mask;

    GaussianBlur(frame,frame_blur,Size(3,3),3,0);
    cvtColor(frame_blur,frame_gray, COLOR_BGR2GRAY);
    inRange(frame_gray,100,300,mask);
    getContour(frame,mask);
    imshow("show",frame);
    waitKey(0);
    

}
    