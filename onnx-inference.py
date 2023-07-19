import numpy as np
import onnxruntime

# Load the ONNX model
#yolo task=detect mode=predict model="/home/limahamad/Desktop/#best.pt" source="/home/limahamad/Desktop/c.jpeg"

model_path = '/home/limahamad/Desktop/MoveTOGoal.onnx'

session = onnxruntime.InferenceSession(model_path)

input_name = session.get_inputs()[0].name
input_shape = session.get_inputs()[0].shape
input_type = session.get_inputs()[0].type

input_data = np.array([[1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2]], np.float32) 
output = session.run(None, {input_name: input_data})
print(output)

