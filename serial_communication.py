import serial, time

if __name__ == '__main__':
    ser = serial.Serial('/dev/ttyUSB0', 9600, timeout = 1)
    ser.reset_input_buffer()
    while True:
        string = str(angle)
        string = string +"\n"
        string = string.encode('utf_8')
        ser.write(string)
        line = ser.readline().decode('utf_8').rstrip()
        print("recieved" , line)
        time.sleep(1)
    
