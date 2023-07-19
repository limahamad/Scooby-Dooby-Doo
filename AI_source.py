#!/home/limahamad/sumo/bin/python3
import numpy as np
import cv2
from ultralytics import YOLO
import math
import serial, time



imgPath = "/home/limahamad/sumo.jpeg"
modelPath = "/home/limahamad/Desktop/best.pt"
detection_model = YOLO(modelPath)
vid = cv2.VideoCapture(0)

while(True):
    ret, frame = vid.read()
    cv2.imwrite("sumo.jpeg", frame)
    det = detection_model(imgPath)
    try :
     boxDim = ((det[0].boxes.xywh).numpy())[0]
     origWidth = det[0].boxes.orig_shape[1]
     origHeight = det[0].boxes.orig_shape[0]
     x = int(boxDim[0])
     y = int(boxDim[1])
     w = boxDim[2]
     h = boxDim[3]
     print(x)
     print(y)
     print(w)
     print(h)
    
     middlePointY = int(origHeight)
     middlePointX = int(origWidth/2)
    
     slope = int((middlePointY - y)/(middlePointX - x))
     angle = math.atan(slope)*180/math.pi
     print(angle)
     
     #frame = cv2.line(frame, (middlePointX, middlePointY),(x,y),(255,0,0), 2)
     #cv2.imwrite("hi.jpeg", frame)
     
     ser = serial.Serial('/dev/ttyUSB0', 9600, timeout = 1)
     ser.reset_input_buffer()
 
     string = str(angle)
     string = string +"\n"
     string = string.encode('utf_8')
     ser.write(string)
     print("sent" , angle)
   
    #if cv2.waitKey(1) & 0xFF == ord('q'):
        #break

    except:
        print("NO SUMOES ARE THERE !!")
vid.release()
cv2.destroyAllWindows()

