# Matrix-Toolkit: A tool for studying Algebra!

# Overview
As a first-year student in Engineering or Computer Science, you are probably learning Algebra, which is a very common subject in universities. Thus, you will acquaint to matrix-related problems, including determinant, rank, inverse,... That's why I started this project. I want to make matrix more approachable, so that we can understand its applications in AI and Robotics. 

# Features
This repo contains a lot of matrix-related components such as determinant, rank, inverse (based on Gauss-Jordan elimination) and eigen, Gram-Schmidt transformation,... 
Read all the files from include/matrix_toolkit/algebra to understand how algorithms actually work and know how to apply it to other problems.

You can use this repo as a library specialized for matrix calculating and analysis.
# Application
There are two common fields that witness the population of matrix: AI and Robotics. In more details, image-processing, interpolation, analysis and prediction, all are related to matrix. However, in this project, I want to focus on Robotics, especially on robot arm motions. Three directories: include/matrix_toolkit/(geometry, robotics, uav) will develop your knowledge about how matrix works in real life. 

In conclusion, matrix is hard (of course), mystery (as its name), but always interesting for science lovers.

# License
This project is licensed under MIT License. See LICENSE file for details.

# Note
[1] This README is written by a non-native writer, it probably contains grammar and context errors, read at your own risk!

[2] The limitation of matrix size is about 10001 x 10001. Optimization will be deployed in the future.

[3] All files are Header-only, applications will be better if you switch to Header-Source seperation.
