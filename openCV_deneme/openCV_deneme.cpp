#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {
    VideoCapture cap(0, CAP_DSHOW);

    if (!cap.isOpened()) {
        cout << "Kamera acilamadi!" << endl;
        return -1;
    }

    Mat frame;

    bool isRunning = true;   
    

    const int roiSize = 200;

    while (isRunning) {
        cap >> frame;

        if (!frame.empty()) {

            int width = frame.cols;
            int height = frame.rows;

            int centerX = width / 2;
            int centerY = height / 2;

            int x = centerX - roiSize / 2;
            int y = centerY - roiSize / 2;
            /* belirlediğimiz değerler ekrana sığıyor mu yoksa sığmıyor mu diye kontrol ettim ardından da gelen değerleri bir 2 boyutlu diziye dönüştürüp
            * oluşan diziyi de tekrardan frame e çevirip griye boyadım hemen ardından da griye boyadığım ekranı tekrardan ana görüntünün üzerine yapıştırdım
            */
            if (x >= 0 && y >= 0 && x + roiSize <= width && y + roiSize <= height) {
                Rect roiRect(x, y, roiSize, roiSize);
                Mat roi = frame(roiRect);
                Mat grayROI;
                cvtColor(roi, grayROI, COLOR_BGR2GRAY);
                
                Mat grayROI_BGR;
                cvtColor(grayROI, grayROI_BGR, COLOR_GRAY2BGR);
                grayROI_BGR.copyTo(frame(roiRect));
            }

            imshow("ROI Grayscale - Canli Goruntu", frame);
        }
        char key = (char)waitKey(1);
        if (key == 'q') {
           isRunning = false;
        }
    }

    cap.release();
    destroyAllWindows();
    return 0;
}
