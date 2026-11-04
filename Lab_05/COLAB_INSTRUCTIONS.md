# Google Colab Execution Instructions

Follow these step-by-step instructions to compile and run your CUDA assignment programs on Google Colab using a free cloud NVIDIA GPU.

> **Note:** The `!` prefix indicates a shell command inside a Google Colab notebook code cell. Do not run these commands in Windows PowerShell.

---

## Step 1: Open Google Colab
Open your web browser and go to:
[https://colab.research.google.com/](https://colab.research.google.com/)

---

## Step 2: Create a New Notebook
Click **File** → **New notebook** (or click **New notebook** in the prompt window).

---

## Step 3: Enable NVIDIA GPU Runtime
1. In the top navigation bar, click **Runtime** → **Change runtime type**.
2. Under **Hardware accelerator**, select **T4 GPU** (if available).
3. Click **Save**.

---

## Step 4: Verify GPU Availability
In the first code cell of your notebook, run:
```bash
!nvidia-smi
```
Press `Shift + Enter` (or click the Play icon). This verifies that the NVIDIA driver and GPU are active and ready.

---

## Step 5: Upload CUDA Source Files
1. On the left sidebar of Google Colab, click the **Folder icon (📁)** to open the Files pane.
2. Drag and drop all five `.cu` source files from your local assignment folder:
   - `q1_device_info.cu`
   - `q2_threads_blocks.cu`
   - `q3_matrix_2d_index.cu`
   - `q4_image_brightness.cu`
   - `q5_matrix_addition.cu`
3. Wait a few seconds until the files appear in the `/content` file list.

---

## Step 6 & 7: Compile and Run Each Program

Run each program in its own separate code cell.

### Program 1: Device Information (`q1_device_info.cu`)
Queries and displays CUDA device properties (name, memory, multiprocessors, warp size, etc.).
```bash
!nvcc q1_device_info.cu -o q1
!./q1
```

### Program 2: Threads and Blocks (`q2_threads_blocks.cu`)
Launches 3 blocks with 4 threads per block to print block ID, thread ID, and global thread ID (0 to 11).
```bash
!nvcc q2_threads_blocks.cu -o q2
!./q2
```

### Program 3: 2D Matrix Index Mapping (`q3_matrix_2d_index.cu`)
Maps a 4×4 matrix using 2×2 thread blocks and prints all 16 unique 2D coordinates.
```bash
!nvcc q3_matrix_2d_index.cu -o q3
!./q3
```

### Program 4: Image Brightness Adjustment (`q4_image_brightness.cu`)
Processes a 512×512 image using a 32×32 grid of 16×16 blocks, adding brightness and clamping at 255.
```bash
!nvcc q4_image_brightness.cu -o q4
!./q4
```

### Program 5: 2D Matrix Addition (`q5_matrix_addition.cu`)
Performs element-wise 2D addition of two 4×4 matrices on the GPU and copies the result back to host memory.
```bash
!nvcc q5_matrix_addition.cu -o q5
!./q5
```

---

## Step 8: Capture Screenshots for College Submission
1. Once each cell finishes running, take clear, genuine screenshots showing:
   - The Colab code cell with the compile and run commands.
   - The actual terminal output produced by the program.
2. Save your screenshots into the `screenshots/` directory in this assignment folder for your college submission.
