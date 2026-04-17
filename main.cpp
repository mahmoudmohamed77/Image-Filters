#include <iostream>
#include <stack>
#include <cstdlib>
#include <vector>
using namespace std;
#include "Image_Class.h"

void resize(Image& image, int newWidth, int newHeight) {

    Image resized(newWidth, newHeight);

    int oldw = image.width;
    int oldh = image.height;

    float Width_Ratio = (float)oldw / newWidth;
    float Height_Ratio = (float)oldh / newHeight;

    for (int i = 0; i < newWidth; i++) {
        for (int j = 0; j < newHeight; j++) {
            for (int k = 0; k < 3; k++) {
                float to_X = (i * Width_Ratio);
                float to_Y = (j * Height_Ratio);

                int nearX = (int)to_X;
                int nearY = (int)to_Y;

                resized(i, j, k) = image(nearX, nearY, k);
            }
        }
    }

    image = resized;
}
void cropping(Image& image, int x, int y, int widthnew, int heightnew) {
    Image crop(widthnew, heightnew);
    for (int i = 0; i < widthnew; i++) {
        for (int j = 0; j < heightnew; j++) {
            for (int k = 0; k < 3; k++) {
                crop(i, j, k) = image(x + i, y + j, k);
            }
        }
    }

    image = crop;
}


void flipHorizontal(Image& image) {
    for (int i = 0; i < image.width / 2; ++i) {
        for (int j = 0; j < image.height; ++j) {
            for (int k = 0; k < 3; ++k) {
                unsigned char temp = image(i, j, k);
                image(i, j, k) = image(image.width - 1 - i, j, k);
                image(image.width - 1 - i, j, k) = temp;
            }
        }
    }
}

void flipVertical(Image& image) {
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height / 2; ++j) {
            for (int k = 0; k < 3; ++k) {
                unsigned char temp = image(i, j, k);
                image(i, j, k) = image(i, image.height - 1 - j, k);
                image(i, image.height - 1 - j, k) = temp;
            }
        }
    }
}

void toBlackAndWhite(Image& image, int threshold = 127) {
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            unsigned int avg = 0;

            for (int k = 0; k < 3; ++k) {
                avg += image(i, j, k);
            }

            avg /= 3;

            image(i, j, 0) = avg;
            image(i, j, 1) = avg;
            image(i, j, 2) = avg;

            if (avg >= threshold) {
                image(i, j, 0) = 255;
                image(i, j, 1) = 255;
                image(i, j, 2) = 255;
            }
            else {
                image(i, j, 0) = 0;
                image(i, j, 1) = 0;
                image(i, j, 2) = 0;
            }
        }
    }
}
void Rotate_Image(Image& image, int choose) {
    int rwidth;
    int rheight;
    if (choose == 1 || choose == 3) {
        rwidth = image.height;
        rheight = image.width;
    }
    if (choose == 2) {
        rwidth = image.width;
        rheight = image.height;
    }
    Image rpho(rwidth, rheight);
    int rx, ry;
    for (int x = 0; x < image.width; x++) {
        for (int y = 0; y < image.height; y++) {
            for (int c = 0; c < image.channels; c++) {
                if (choose == 1) {
                    rx = image.height - 1 - y;
                    ry = x;
                    rpho(rx, ry, c) = image(x, y, c);
                }
                if (choose == 2) {
                    rx = image.width - 1 - x;
                    ry = image.height - 1 - y;
                    rpho(rx, ry, c) = image(x, y, c);
                }
                if (choose == 3) {
                    rx = y;
                    ry = image.width - 1 - x;
                    rpho(rx, ry, c) = image(x, y, c);
                }
            }
        }
    }
    image = rpho;
}
void merge(Image& image, Image& image2) {
    int width = min(image.width, image2.width);
    int height = min(image.height, image2.height);
    Image image3(width, height);
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            for (int k = 0; k < 3; k++) {
                unsigned int pixel1 = image(i, j, k);
                unsigned int pixel2 = image2(i, j, k);
                unsigned int pixel3 = (unsigned int)(.5 * pixel1 + .5 * pixel2);
                image3(i, j, k) = pixel3;
            }
        }
    }
    image = image3;
}
void  GrayscaleConversion(Image& image) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            unsigned int avg = 0;
            for (int k = 0; k < 3; k++) {
                avg += image(i, j, k);
            }
            avg /= 3;
            image(i, j, 0) = avg;
            image(i, j, 1) = avg;
            image(i, j, 2) = avg;
        }
    }
}
void Darken_and_Lighten(Image& image) {
    string s;
    cout << "Darken or Lighten mode:" << endl; ;
    cin >> s;
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            int m = 0, p = 0;
            for (int k = 0; k < 3; k++) {
                m = .5 * image(i, j, k);
                if (s == "Darken") {
                    m = .5 * image(i, j, k);
                    if (image(i, j, k) - m < 0) {
                        image(i, j, k) = 0;
                    }
                    else {
                        p = image(i, j, k) - m;
                        image(i, j, k) = p;
                    }
                }
                else if (s == "Lighten") {
                    if (m + image(i, j, k) > 255) {
                        image(i, j, k) = 255;
                    }
                    else {
                        m += image(i, j, k);
                        p = m;
                        image(i, j, k) = p;
                    }
                }
            }
        }
    }
}
void DetectImage_Edges(Image& image) {
    Image gray(image.width, image.height);
    Image image2(image.width, image.height);
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            unsigned int avg = 0;
            for (int k = 0; k < 3; k++) {
                avg += image(i, j, k);
            }
            avg /= 3;

            gray(i, j, 0) = avg;
            gray(i, j, 1) = avg;
            gray(i, j, 2) = avg;

        }
    }
    for (int i = 1; i < image.width - 1; i++) {
        for (int j = 1; j < image.height - 1; j++) {
            int v = 0;
            int x = abs(gray(i, j, 0) - gray(i + 1, j, 0));
            int y = abs(gray(i, j, 0) - gray(i, j + 1, 0));
            int total = x + y;

            int edges = 45;
            if (total > edges) {
                v = 0;
            }
            else {
                v = 255;;
            }
            for (int k = 0; k < 3; k++) {
                image2(i, j, k) = v;
            }
        }
    }
   image = image2;
}
void yellow_filter(Image& image) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            unsigned char r = image(i, j, 0);
            unsigned char g = image(i, j, 1);
            unsigned char b = image(i, j, 2);

            int x = min(255, (int)(r + 40));
            int y = min(255, (int)(g + 40));
            int z = max(0, (int)(b - 40));

            image(i, j, 0) = x;
            image(i, j, 1) = y;
            image(i, j, 2) = z;
        }
    }
}
void Invert_Image(Image& image) {
    for (int x = 0; x < image.width; x++) {
        for (int y = 0; y < image.height; y++) {
            for (int c = 0; c < image.channels; c++) {
                image(x, y, c) = 255 - image(x, y, c);
            }
        }
    }
}

void frame(Image& image, char choose, int red, int green, int blue, int TH, char choose2, int space) {
    Image fpho = image;
    if (choose == 'n') {
        for (int x = 0; x < image.width; x++) {
            for (int y = 0; y < image.height; y++) {
                if (x < TH || y < TH || x >= image.width - TH || y >= image.height - TH) {
                    fpho(x, y, 0) = red;
                    fpho(x, y, 1) = green;
                    fpho(x, y, 2) = blue;
                }
            }
        }
    }
    else if (choose == 'd') {
        for (int x = 0; x < image.width; x++) {
            for (int y = 0; y < image.height; y++) {
                if (choose2 == 'c') {
                    if (x < TH || y < TH || x >= image.width - TH || y >= image.height - TH) {
                        if ((x + y) % 2 == 0) {
                            fpho(x, y, 0) = 0;
                            fpho(x, y, 1) = 0;
                            fpho(x, y, 2) = 0;
                        }
                        else {
                            fpho(x, y, 0) = 255;
                            fpho(x, y, 1) = 255;
                            fpho(x, y, 2) = 255;
                        }
                    }
                }
                else if (choose2 == 'l') {
                    if (x < TH || y < TH || x >= image.width - TH || y >= image.height - TH) {
                        fpho(x, y, 0) = red;
                        fpho(x, y, 1) = green;
                        fpho(x, y, 2) = blue;
                    }
                    if ((x < 2 * TH + space && x >= TH + space)
                        || (x < image.width - (TH + space) && x >= image.width - (2 * TH + space))
                        || (y < 2 * TH + space && y >= TH + space)
                        || (y >= image.height - (2 * TH + space) && y < image.height - (TH + space))) {
                        fpho(x, y, 0) = red;
                        fpho(x, y, 1) = green;
                        fpho(x, y, 2) = blue;
                    }
                }
            }
        }
    }
    image = fpho;
}
void THE_FILTER_OF_BLUR(Image& image, int ke) {
    Image blur = image;
    int rad = ke / 2;
    vector<vector<vector<int>>> pred(image.width + 1, vector<vector<int>>(image.height + 1, vector<int>(image.channels, 0)));
    for (int i = 1; i <= image.width; i++) {
        for (int j = 1; j <= image.height; j++) {
            for (int k = 0; k < image.channels; k++) {
                pred[i][j][k] = image(i - 1, j - 1, k) + pred[i][j - 1][k];
            }
        }
    }
    for (int j = 1; j <= image.height; j++) {
        for (int i = 1; i <= image.width; i++) {
            for (int k = 0; k < image.channels; k++) {
                pred[i][j][k] += pred[i - 1][j][k];
            }
        }
    }
    for (int i = 1; i <= image.width; i++) {
        for (int j = 1; j <= image.height; j++) {
            for (int k = 0; k < image.channels; k++) {
                int x = max(i - rad, 1);
                int y = max(j - rad, 1);
                int m2 = min(i + rad, image.width);
                int d2 = min(j + rad, image.height);
                int sum = pred[m2][d2][k] - pred[x - 1][d2][k] - pred[m2][y - 1][k] + pred[x - 1][y - 1][k];
                int area = pow(2 * rad + 1, 2);
                blur(i - 1, j - 1, k) = sum / area;
            }

        }
    }
    image = blur;

}
void Make_it_purple(Image& image, int purpule = 30) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            int r = image(i, j, 0);
            int g = image(i, j, 1);
            int b = image(i, j, 2);
            int nr = min(255, r + purpule);
            int ng = max(0, g - purpule);
            int bn = min(255, b + purpule);
            image(i, j, 0) = nr;
            image(i, j, 1) = ng;
            image(i, j, 2) = bn;

        }
    }
}
void infrared(Image& image) {
    GrayscaleConversion(image);
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            for (int k = 0; k < 3; ++k) {
                image(i, j, 0) = 255;

            }
        }
    }
}

int main() {
    string filename;
    cout << "Enter the filename of the image: ";
    cin >> filename;
    Image image(filename);
    stack<Image> come_back;
    while (true) {

        cout << "1. Convert to greyscale\n";
        cout << "2. Convert to black and white\n";
        cout << "3. Invert Image\n";
        cout << "4. Merge Images\n";
        cout << "5. Horizontal flip\n";
        cout << "6. Vertical flip\n";
        cout << "7. Darken or Lighten Image\n";
        cout << "8. Rotate_Image\n";
        cout << "9. Crop\n";
        cout << "10. Detect Image Edges\n";
        cout << "11. Add a Frame to the Picture\n";
        cout << "12. Resize the Image\n";
        cout << "13. Apply blur\n";
        cout << "14. Infrared\n";
        cout << "15. Convert to yellow\n";
        cout << "16 Convert to purple\n";
        cout << "17. Undo\n";
        cout << "18. Save image\n";
        cout << "19. Exit\n";
        cout << "Choose an option: ";

        string choice;
        cin >> choice;

        if (choice == "1") {
            come_back.push(image);
            GrayscaleConversion(image);
            cout << "Image converted to greyscale.\n";
        }
        else if (choice == "12") {
            come_back.push(image);
            cout << "this is the width and height of the current image\n";
            cout << image.width << " " << image.height << "\n";
            int newWidth, newHeight;
            cout << "Enter preferred width: \n";
            cin >> newWidth;
            cout << "Enter preferred height: \n";
            cin >> newHeight;

            resize(image, newWidth, newHeight);
            cout << "Image has been resized successfully\n";

        }
        else if (choice == "14") {
            come_back.push(image);
            infrared(image);
            cout << "image has been converted to infrared successfully\n";
        }
        else if (choice == "7") {
            come_back.push(image);
            Darken_and_Lighten(image);
            cout << "image has been converted image successfully\n";
        }
        else if (choice == "10") {
            come_back.push(image);
            DetectImage_Edges(image);
            cout << "image has been converted to edge successfully\n";
        }
        else if (choice == "15") {
            come_back.push(image);
            yellow_filter(image);
            cout << "image has been converted to yellow\n";
        }
        else if (choice == "9") {
            come_back.push(image);
            int x, y, widthnew, heightnew;
            cout << "choose the coords of the crop start (x,y)\n";
            cout << "x between 0 and " << (image.width - 1) << ", y between 0 and " << (image.height - 1) << "\n";
            cin >> x >> y;
            cout << "choose the width and height of the cropped image\n";
            cout << "Width between 1 and " << (image.width - x) << " and height between 1 and " << (image.height - y) << "\n";
            cin >> widthnew >> heightnew;
            cropping(image, x, y, widthnew, heightnew);
            cout << "image successfully cropped\n";


        }
        else if (choice == "2") {
            come_back.push(image);
            int threshold = 127;
            cout << "Enter threshold (default 127): ";
            cin >> threshold;
            toBlackAndWhite(image, threshold);

            cout << "Image converted to black and white.\n";
        }
        else if (choice == "5") {
            come_back.push(image);
            flipHorizontal(image);

            cout << "Image flipped horizontally.\n";
        }
        else if (choice == "4") {
            come_back.push(image);
            string filename2;
            cout << "Enter the second image filename2:" << endl;
            cin >> filename2;
            Image image2(filename2);
            merge(image, image2);
            cout << "merge successful";
        }
        else if (choice == "6") {
            come_back.push(image);
            flipVertical(image);
            cout << "Image flipped vertically.\n";

        }
        else if (choice == "8") {
            come_back.push(image);
            int choose;
            cout << "Pleas,enter your choice" << endl;
            cout << "Please,click on 1 if you want to Rotate with 90" << endl;
            cout << "Please,click on 2 if you want to Rotate with 180" << endl;
            cout << "Please,click on 3 if you want to Rotate with 270" << endl;
            cin >> choose;
            Rotate_Image(image, choose);
            cout << "Image rotated successfully.\n";
        }
        else if (choice == "3") {
            come_back.push(image);
            Invert_Image(image);
            cout << "Image inverted successfully.\n";
        }
        else if (choice == "11") {
            come_back.push(image);
            char choose, choose2;
            int r, g, b, thick, gap_area;
            cout << "Pleas,enter your choice click on n for normal frame or d for decorated" << endl;
            cin >> choose;
            while (choose != 'n' && choose != 'd') {
                cout << "Ivalid choice please enter n or d" << endl;
                cin >> choose;

            }
            if (choose == 'n') {
                cout << "Please, enter the values of RGB of frame" << endl;
                cout << "Please enter the value of red:" << endl;
                cin >> r;
                cout << "value of green:" << endl;
                cin >> g;
                cout << "value of blue:" << endl;
                cin >> b;
            }
            else if (choose == 'd') {
                cout << "Pleas,if you want chess frame click on c if you want line frame click on l " << endl;
                cin >> choose2;
                while (choose2 != 'c' && choose2 != 'l') {
                    cout << "Ivalid choice please enter c or l" << endl;
                    cin >> choose2;
                }
                if (choose2 == 'l') {
                    cout << "Please,enter the value of gap:" << endl;
                    cin >> gap_area;
                    cout << "Please, enter the values of RGB of frame" << endl;
                    cout << "Please enter the value of red:" << endl;
                    cin >> r;
                    cout << "value of green:" << endl;
                    cin >> g;
                    cout << "value of blue:" << endl;
                    cin >> b;
                }
            }
            cout << "Please, enter the thickness of frame:";
            cin >> thick;
            frame(image, choose, r, g, b, thick, choose2, gap_area);
            cout << "Image framed successfully.\n";
        }
        else if (choice == "13") {
            come_back.push(image);
            int kernal = 15;
            int power_of_blur = 0, p;
            cout << "Choose the power of bluring" << endl;
            cout << "Enter 1 to weak blur" << endl;
            cout << "Enter 2 to medium power of blur" << endl;
            cout << "Enter 3 to strong blur" << endl;
            cout << "Enter 4 to ultra strong power of blur" << endl;
            cin >> p;
            if (p == 1) {
                kernal = 9;
                power_of_blur = 1;
            }
            else if (p == 2) {
                kernal = 13;
                power_of_blur = 2;
            }
            else if (p == 3) {
                kernal = 15;
                power_of_blur = 4;
            }
            else if (p == 4) {
                kernal = 19;
                power_of_blur = 6;
            }
            for (int i = 0; i < power_of_blur; i++) {
                THE_FILTER_OF_BLUR(image, kernal);
            }

            cout << "Image has been blurred successfully\n";
        }
        else if (choice == "16"){
            come_back.push(image);
            int purpility = 40;
            Make_it_purple(image, purpility);
            cout << "Converted to purple successfully\n";
    }


            else if (choice == "17") {
                if (!come_back.empty()) {
                    image = come_back.top();
                    come_back.pop();
                }
        }
            else if (choice == "18") {
                cout << "Pls enter image name to store new image\n";
                cout << "and specify extension .jpg, .bmp, .png, .tga: ";
                cin >> filename;
                image.saveImage(filename);
                system(filename.c_str());
                cout << "Image saved and opened.\n";
            }

            else if (choice == "19" || choice == "exit") {
                cout << "Exiting program.\n";
                break;
                }
            else {
                cout << "Invalid option, try again.\n";
            }
        }
            return 0;
}
