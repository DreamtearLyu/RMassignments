#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

void contouR(Mat mask,Mat show,string color){
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    
    findContours(mask,contours,hierarchy,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
    vector<vector<Point>> conPoly(contours.size());
    vector<Rect> boundRect(contours.size());
    for(int i=0;i<contours.size();i++){
        if (color=="blue"){
            //drawContours(show,contours,-1,Scalar(0,255,255));
            approxPolyDP(contours[i],conPoly[i],2,true);//拟合
            drawContours(show,conPoly,i,Scalar(0,255,255),1);
            boundRect[i]=boundingRect(conPoly[i]);
            rectangle(show,boundRect[i].tl(),boundRect[i].br(),Scalar(0,255,255),2);
        }
        else{
            //drawContours(show,contours,-1,Scalar(128,255,0));
            approxPolyDP(contours[i],conPoly[i],2,true);//拟合
            drawContours(show,conPoly,i,Scalar(128,255,0),1);
            boundRect[i]=boundingRect(conPoly[i]);
            rectangle(show,boundRect[i].tl(),boundRect[i].br(),Scalar(128,255,0),2);
        }   
    }
    
    
    
    


}

int main(){
    Mat frame=imread("2.png");
    Mat frame_HSV,frame_blur,blueMask,redMask;
    Mat frame_canny_blue,frame_canny_red;
    
    cvtColor(frame,frame_HSV,COLOR_BGR2HSV);
    GaussianBlur(frame_HSV,frame_blur,Size(3,3),3,0);
    
    //二值化
    inRange(frame_blur,Scalar(100,43,46),Scalar(124,255,255),blueMask);
    
    inRange(frame_blur,Scalar(0,80,80),Scalar(10,255,255),redMask);

    
    
    contouR(blueMask,frame,"blue");
    contouR(redMask,frame,"red");
    imshow("show",frame);
    //imshow("debug",blueMask);
    waitKey(0);    
    
}