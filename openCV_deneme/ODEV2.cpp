#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;


int hMin = 0, sMin = 0, vMin = 0;
int hMax = 179, sMax = 255, vMax = 255;

int main()
{
    VideoCapture cap(0);

    if (!cap.isOpened()) {
        cout << "Kamera acilamadi!" << endl;
        return -1;
    }


    namedWindow("Kontrol Paneli", WINDOW_AUTOSIZE);

    createTrackbar("H Min", "Kontrol Paneli", &hMin, 179);
    createTrackbar("H Max", "Kontrol Paneli", &hMax, 179);
    createTrackbar("S Min", "Kontrol Paneli", &sMin, 255);
    createTrackbar("S Max", "Kontrol Paneli", &sMax, 255);
    createTrackbar("V Min", "Kontrol Paneli", &vMin, 255);
    createTrackbar("V Max", "Kontrol Paneli", &vMax, 255);

    Mat frame, hsv, mask;
    bool isWorking = true;

    while (isWorking)
    {
        cap >> frame;
        if (frame.empty()) {
            isWorking = false;
        }

        //ÖNCELÝKLE DIÞ KAMERADAN ALINAN GÖRÜNTÜLERÝ HSV TÝPÝNE ÇEVÝREREK DAHA ÝÞLENEBÝLÝR HALE GETÝRÝP ARDINDAN DA GÖRÜNTÜYÜ ÝÞLÝYORUZ
        cvtColor(frame, hsv, COLOR_BGR2HSV);

        // HSV araligina gore maske
        inRange(
            hsv,
            Scalar(hMin, sMin, vMin),
            Scalar(hMax, sMax, vMax),
            mask
        );

        imshow("Orijinal Goruntu", frame);
        imshow("Maske (Siyah-Beyaz)", mask);


        char key = (char)waitKey(1);
        if (key == 'q' || key == 'Q') {
            isWorking = false;
        }
    }

    cap.release();
    destroyAllWindows();
    return 0;
}
