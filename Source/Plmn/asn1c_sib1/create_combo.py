import os

OUTPUT_FILE = "asn1_combo.c"
EXCLUDE_FILES = ["converter-sample.c", OUTPUT_FILE]

def create_combo_file():
    c_files = [f for f in os.listdir('.') if f.endswith('.c')]
    
    with open(OUTPUT_FILE, 'w') as outfile:
        outfile.write("/* aaaa*/\n")
        
        count = 0
        for f in c_files:
            if f in EXCLUDE_FILES:
                continue
            outfile.write(f'#include "{f}"\n')
            count += 1
            
        print(f"Da gop {count} file .c vao trong {OUTPUT_FILE}")

if __name__ == "__main__":
    create_combo_file()