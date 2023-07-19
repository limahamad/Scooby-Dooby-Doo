This project is focused on designing, building, and programming autonomous sumo robot for the competitive world of Sumo Robotics. This sumo robot combines elements of engineering, robotics, and artificial intelligence to create powerful sumo robot capable of battling opponents in the Sumo ring.

   ![sumoDetect6](https://github.com/limahamad/Scooby-Dooby-Doo/assets/88988140/dea04cda-69e4-4cf5-b67e-2af43d683f92)


Key Features:
AI and Machine Learning, intelligent Sensor Integration, powerful Actuators, robust Mechanical Design, ans hight speed processing.

Join us on this exciting journey as we push the boundaries of robotics and artificial intelligence in the world of Sumo Robotics.This project offers a thrilling opportunity to delve into the world of autonomous robots. Let's create Mr Scooby who will dominates the ring!

Prerequisites:

1. Python (Virtual Environment) - Version 3.9.13
2. CUDA - Version 11.2
3. PyTorch - Version 2.0.1+cu118
4. unity - 2021
5. mlagents - version 1.0.8

Note: Please ensure that you have these prerequisites installed before proceeding with the project setup.

Object Detection :

Mr Scooby utilizes the YOLOv8 (You Only Look Once) object detection algorithm with a custom dataset. YOLOv8 is a state-of-the-art real-time object detection algorithm known for its speed and accuracy.

   Data Collection and Labeling: The dataset used for training consisted of more the 2  thousands pictures collected from multiple sources and was manually labeled using Roboflow, a popular tool for data annotation and management.You can find the labeled dataset at the following Roboflow link: https://app.roboflow.com/just-knpj1/2023-otmc1/3



![roboflowSumo](https://github.com/limahamad/Scooby-Dooby-Doo/assets/88988140/46dc980b-8e4d-47a0-b1eb-dd5ed4259e93)



 Training:

The YOLOv8 model was used for training.The training produced best.pt file, the best weights recorded during training:   
To train yolov8 on a custom dataset follow this notebook : [https://colab.research.google.com/drive/1aE4f8ClewPzLjwffYJvBN6yPZzmcAEal#scrollTo=5L29HzHwATSB](https://colab.research.google.com/drive/1aE4f8ClewPzLjwffYJvBN6yPZzmcAEal?usp=sharing)https://colab.research.google.com/drive/1aE4f8ClewPzLjwffYJvBN6yPZzmcAEal?usp=sharing

Sumo Robot proceeds to determine the object's center position. Using mathematical calculations, the angle between the forward direction of the Sumo Robot and the detected object is accurately measured.
By analyzing the relative positions of the object and the robot, the precise direction of movement is determined. This directional information is then visually represented on the captured picture or image.


![sumoDetect2](https://github.com/limahamad/Scooby-Dooby-Doo/assets/88988140/2762fcb0-844a-4deb-8f61-1f52c393b7e2)


Reinforcement learning (RL):

Our Sumo Robot employs reinforcement learning (RL) techniques to enhance its performance. Reinforcement learning involves training an agent (the Sumo Robot) to make sequential decisions in an environment(the arena) to maximize rewards. By receiving feedback in the form of rewards or penalties based on its actions, The robot learnt optimal strategies for pushing opponents out of the ring. This stage includes :

   a) Simulated environment 
   
   The Unity game engine provides a powerful platform for creating virtual environments and simulations. In this project, Unity environment was utilized to create a simulated Sumo environment for training the sumo robot using a combination of Unity's built-in physics engine, custom scripts, as it is difficult to train the robot in the real world.




![unityScreenshot2](https://github.com/limahamad/Scooby-Dooby-Doo/assets/88988140/aeaef432-4c63-4a97-9afa-1a94776a048a)



   b. simulated agent :
   
   The simulated agent is designed to mimic the behavior and characteristics of the real Sumo Robot, allowing for training, testing, and experimentation in a virtual setting.
This simulated sumo can acquire skills through reinforcement learning.



![image (1)](https://github.com/limahamad/Scooby-Dooby-Doo/assets/88988140/5db51a45-5f06-4ea5-bff9-92d76b2dd627)



   d. ML-Agent:
   
   ML-Agent is a Unity extension that allows developers to implement machine learning algorithms and train intelligent agents in virtual environments.
We used the simulated environment that we created before to train our robot virtually ,the agent, representing the Sumo Robot, interacted with the virtual environment, learned from its experiences, and improved its decision-making abilities through reinforcement learning. The training process involved defining the agent's behaviors, rewards, and penalties within the  Robot to learn and adapt its strategies based on the feedback received .



![Screenshot 2023-05-09 232904](https://github.com/limahamad/Scooby-Dooby-Doo/assets/88988140/d0d5fd4d-a6f6-4278-b9af-fbcd8b63cd74)


   e. ONNX model inference :
   
 After the training step, the Sumo Robot's reinforcement learning process resulted in an ONNX (Open Neural Network Exchange) model. ONNX is an open format for representing machine learning models.
   To gain a deeper understanding of the trained model, Norton, an ONNX model inspection tool, was utilized. Norton provides valuable insights into the structure and inner workings of the ONNX model. https://netron.app/


Low level python API:

   To perform inference with the trained model, a low-level API in Python was utilized. This low-level API provides direct access to the underlying functionality of the machine learning framework and allows for fine-grained control over the inference process.
   1.Load the trained mode
   2.Prepare the input data for inference
   3.Pass the preprocessed input data
   4.Retrieve the output predictions from the model 
   5.Use the processed predictions to make decisions



Serial Communication:

  In the Sumo Robot system, the inputs are initially detected by an ESP32 microcontroller,  which captures data from various sensors, such as infrared sensors snd  line sensors, to gather information about the environment and opponent robots. The ESP32 then communicates this sensor data to a Raspberry Pi via serial communication.



   ![sumoDetct5](https://github.com/limahamad/Scooby-Dooby-Doo/assets/88988140/d714ddc8-1bd9-4876-98f1-e75e84f42e41)

   

   The Raspberry Pi acts as the main processing unit and decision-maker in the system. It receives the sensors and camera data from the ESP32 through the serial communication interface. Utilizing its processing power and computational capabilities, the Raspberry Pi performs decision-making algorithms, object detection using the trained model It determines the optimal actions or movements for the Sumo Robot.

You can access the full document here https://www.canva.com/design/DAFodTLk0Jg/KW5FADIeHRLF-P7pG7nBgg/edit?analyticsCorrelationId=b690354c-1185-4b0c-95a5-f1f88fc88dee

