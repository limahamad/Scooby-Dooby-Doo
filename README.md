# Scooby-Dooby-Doo
This project is focused on designing, building, and programming autonomous sumo robot for the competitive world of Sumo Robotics. This sumo robot combines elements of engineering, robotics, and artificial intelligence to create powerful sumo robot capable of battling opponents in the Sumo ring.

![image](https://github.com/limahamad/SUMO2023/assets/88988140/fea8560b-c86f-4407-9517-0a9e3a82ad04)

Key Features:
1. AI and Machine Learning.
2. Intelligent Sensor Integration.
3. Powerful Actuators.
4. Robust Mechanical Design.
5. Hight speed processing.


Join us on this exciting journey as we push the boundaries of robotics and artificial intelligence in the world of Sumo Robotics.This project offers a thrilling opportunity to delve into the world of autonomous robots. Let's create Mr Scooby who will dominates the ring!

//Software 
1. Object Detection :

Mr Scooby utilizes the YOLOv8 (You Only Look Once) object detection algorithm with a custom dataset. YOLOv8 is a state-of-the-art real-time object detection algorithm known for its speed and accuracy.

Data Collection and Labeling: The dataset used for training consisted of more the 2  thousands pictures collected from multiple sources and was manually labeled using Roboflow, a popular tool for data annotation and management.

![roboflowSumo](https://github.com/limahamad/Scooby-Dooby-Doo/assets/88988140/46dc980b-8e4d-47a0-b1eb-dd5ed4259e93)

Training:

The YOLOv8 model was used for training.The training produced best.pt file, the best weights recorded during training:   
To train yolov8 on a custom dataset follow this notebook : [https://colab.research.google.com/drive/1aE4f8ClewPzLjwffYJvBN6yPZzmcAEal#scrollTo=5L29HzHwATSB](https://colab.research.google.com/drive/1aE4f8ClewPzLjwffYJvBN6yPZzmcAEal?usp=sharing)https://colab.research.google.com/drive/1aE4f8ClewPzLjwffYJvBN6yPZzmcAEal?usp=sharing

Sumo Robot proceeds to determine the object's center position. Using mathematical calculations, the angle between the forward direction of the Sumo Robot and the detected object is accurately measured.
By analyzing the relative positions of the object and the robot, the precise direction of movement is determined. This directional information is then visually represented on the captured picture or image.


2. Reinforcement learning (RL):
   our Sumo Robot employs reinforcement learning (RL) techniques to enhance its performance. Reinforcement learning involves training an agent (the Sumo Robot) to make sequential decisions in an environment(the arena) to maximize rewards. By receiving feedback in the form of rewards or penalties based on its actions, The robot learnt optimal strategies for pushing opponents out of the ring. This stage includes :

   a) Simulated environment The Unity game engine provides a powerful platform for creating virtual environments and simulations. In this project, Unity environment was utilized to create a simulated Sumo environment for training the sumo robot using a combination of Unity's built-in physics engine, custom scripts, as it is difficult to train the robot in the real world.



![Screenshot 2023-06-30 203417](https://github.com/limahamad/Scooby-Dooby-Doo/assets/88988140/7e0f7b79-ec3a-422e-af48-e35a0fb08d2f)









