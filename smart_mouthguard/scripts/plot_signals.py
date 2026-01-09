import pandas as pd
import matplotlib.pyplot as plt

# Example data paths
LEFT = "data/examples/fsr_left_example.csv"
RIGHT = "data/examples/fsr_right_example.csv"
CENTER = "data/examples/fsr_center_example.csv"

def main():
    left = pd.read_csv(LEFT)
    right = pd.read_csv(RIGHT)
    center = pd.read_csv(CENTER)

    plt.figure()
    plt.plot(left["time_s"], left["fsr_value"], label="Left")
    plt.plot(right["time_s"], right["fsr_value"], label="Right")
    plt.plot(center["time_s"], center["fsr_value"], label="Center")
    plt.legend()
    plt.xlabel("Time (s)")
    plt.ylabel("Signal")
    plt.title("Combined FSR Signals")
    plt.show()

if __name__ == "__main__":
    main()
