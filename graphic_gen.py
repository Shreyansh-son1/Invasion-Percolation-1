import os
from PIL import Image

# Ensure Ghostscript is properly configured (required for EPS to PNG conversion)
# You may need to set the path manually if it's not found automatically
# Example (Windows): Image.DLL_PATH = r"C:\path\to\gs\bin\gswin64c.exe"

def convert_eps_to_png():
    for filename in os.listdir('.'):
        if filename.lower().endswith('.eps'):
            png_filename = os.path.splitext(filename)[0] + '.png'
            try:
                with Image.open(filename) as img:
                    img.load(scale=2)  # Optional: Increase resolution
                    img.save(png_filename, 'PNG')
                    print(f"Converted: {filename} -> {png_filename}")
            except Exception as e:
                print(f"Failed to convert {filename}: {e}")

if __name__ == "__main__":
    convert_eps_to_png()
