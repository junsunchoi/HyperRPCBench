# Execute this code in chipyard/sw/fleetbench/fleetbench/rpc
# (equivalent to fleetbench/rpc of the HyperRPCBench repo root)

# Prerequisites
# 1. Create a backup directory of protos called "protos_backup"
# 2. Install HyperCompressBench and set hcb_dir  

# TODO
# - Change reqresp to ['request'] only

import re
import os
import random
import math
import subprocess

subprocess.run('cp -r protos_backup/* protos/', shell=True)

print("Part 1: Rewrite the message setter header files")
# Part 1: Rewrite the message setter header files
#   (1) Include the header file that contains the string.
#     The format is #include "fleetbench/rpc/protos/strings/P0requestMessage0.h"
#     This header file should include the string variables s1, s2, s3, s4.
#     To avoid bazel build error, uniquify the variable name.
#     ex) p0reqM0S1, p0reqM0S2, ...
#   (2) Replace s->substr(a, b) with s1/2/3/4.substr(counter, counter+length)
#   (3) (Optional but will be good to do) Remove the part where string s is
#     passed from another function

combinations = [(proto, reqresp, message)
        for proto in range(11)
        for reqresp in ['request', 'response']
        for message in range(3)
]

# A dictionary to store string length stats
# Key: fn name, Value: total string length
strlen = {}

for combination in combinations:
        proto, reqresp, message = combination

        # Define function name pattern & "substr(a,b)" pattern to find in the file
        pattern_fn = re.compile(r'fleetbench_rpc_P'+str(proto)+ \
                '_' + reqresp + \
                '_Message' + str(message) + \
                '_Set_[1-4]'
        )
        pattern_substr = re.compile(r"\b\w*->set_f_\d+\((s)->substr\((\d+),\s*(\d+)\)\);")
        
        # Open the file to be modified
        access_message_path = f"protos/P{proto}/{reqresp}/access_message{message}.h"
        print(access_message_path)
        f = open(access_message_path)
        content = f.readlines()
        f.close()
        
        # Initialize variables per each file
        counter = 0 # String length counter in each function
        set_fn = 0 # Set function: from 1 to 4
        fnname = 'First Dummy' # Placeholder for the function name
        newlines = [] # Placeholder for new lines to write (per file)
        
        # Include the header file that contains the strings
        first_line = f"#include \"fleetbench/rpc/protos/strings/P{proto}{reqresp}Message{message}.h\"\n"
        newlines.append(first_line)

        for line in content:
                # Detect function
                ### "inline void fleetbench_rpc_P{0to10}_response_Message{0to2}_Set_{1to4}(..."
                if line.strip().startswith('inline void'):
                        if fnname != 'First Dummy':
                                strlen[fnname] = counter
                        fnname = line.split(' ')[2].split('(')[0]
                        if pattern_fn.search(fnname):
                                counter = 0 # Initialize the counter if new function is faced
                                set_fn += 1

                # Find a line that uses s->substr(a, b)
                match = pattern_substr.search(line)
                # Replace such line to sX->substr(counter, counter+length)
                if match:
                        length = int(match.group(3)) - int(match.group(2))
                        newline = pattern_substr.sub(
                                f"{match.group(0)[:match.start(1)-match.start()]}p{proto}{reqresp}M{message}S{set_fn}.substr({counter}, {counter+length}{match.group(0)[match.end(3)-match.start():]}"
                                ,line
                        )
                        counter += length
                else:
                        newline = line

                newlines.append(newline)
        
        # Write the modified lines to the file
        # access_message_test_path = f"test/P{proto}_{reqresp}_access_message{message}.h"
        # Use access_message_path instead of access_message_test_path (to replace)
        access_message_test_path = access_message_path
        with open(access_message_test_path, 'w') as file:
                file.writelines(newlines)

# Write string length stats
stats_path = f"stats.txt"
with open(stats_path, 'w') as file:
        for key, value in strlen.items():
                file.write(f"{key}: {value}\n")

print("Part 2: Generate header files that contains the string")
# Part 2: Generate header files that contains the string
#   that is included in the proto message.
#   The header file path is "fleetbench/rpc/protos/strings/P0RequestMessage0.h"
#   (1) Generate a table of HyperCompressBench file size - list of files
#   (2) Use the string length stats (strlen) to map
#     the proto string length to a HyperCompressBench file
#     by indexing the table in (1)
#   (3) Make the selected HyperCompressBench file to a string variable.
#     The string variable's name should be s1, s2, s3, s4.

# Be careful: Make the hcb_dir below direct to the HyperCompressBench path
hcb_dir = 'third_party/HyperCompressBench' + \
        'HyperCompressBench/extracted_benchmarks/Snappy-COMPRESS/'

# (1)
sizes = [2**i for i in range(10, 25)]
size_filename_map = {size: [] for size in sizes}
for file in os.listdir(hcb_dir):
        file_path = os.path.join(hcb_dir, file)
        if os.path.isfile(file_path) and not file.endswith('.comp'):
                file_size = os.path.getsize(file_path)
                size_filename_map[file_size].append(file)

# (2)
mapping_file = 'mapping'
subprocess.run("rm -rf mapping", shell=True)
l = list(strlen.values())
i = 0
if os.path.isdir("protos/strings"):
        subprocess.run("rm -rf protos/strings", shell=True)
subprocess.run("mkdir -p protos/strings", shell=True)
for combination in combinations:
        proto, reqresp, message = combination
        header_path = f"protos/strings/P{proto}{reqresp}Message{message}.h"
        subprocess.run(f"touch {header_path}", shell=True)
        print(header_path)      
        
  # Add ifndef to prevent the header to be included multiple times
        header_name = f"P{proto}{reqresp}Message{message}_H".upper()
        ifndef = ['#ifndef '+header_name+'\n', '#define '+header_name+'\n']
        with open(header_path, 'a') as file:
                file.writelines(ifndef);
        unique_per_message = 24*proto + 12*(0 if reqresp=='request' else 1) + 4*message
        select_per_message = 12*proto + 3*(0 if reqresp=='request' else 1) + message
        string_length = max(l[unique_per_message: unique_per_message+4])
        for set_fn in range(1, 5):
                # string_length = l[i]; i += 1; # This is when a HCB file is unique per setter
                var = f"p{proto}{reqresp}M{message}S{set_fn}" # String variable name is p0reqM0S1, 2, 3, 4
    
                # Here, find a HCB file whose size is the closest power of 2 to the string length
                # This policy will minimize the binary size
                # Another policy can be to find among all files greater than the string length
                # Set minimum size_to_index to 1024
                # string_length of 0 should be an exception case
                if string_length == 0:
                        with open(header_path, 'a') as file:
                                file.write(f"std::string {var} = \"a\";\n")
                        print("Strlen=0")
                        with open(mapping_file, 'a') as file:
                            file.write(f"p{proto}{reqresp}m{message}s{set_fn}: Nothing\n")
                else:
                        print("Strlen!=0")
                        size_to_index = max(1024, int(math.pow(2, math.ceil(math.log2(string_length)))))
                        # Modify the line below to fix the file selection
                        # selected_file = random.choice(size_filename_map[size_to_index])
                        file_to_choose = select_per_message % len(size_filename_map[size_to_index])
                        selected_file = size_filename_map[size_to_index][file_to_choose]
                        print(f"p{proto}{reqresp}m{message}s{set_fn}: {selected_file}")
                        with open(mapping_file, 'a') as file:
                            file.write(f"p{proto}{reqresp}m{message}s{set_fn}: {selected_file}\n")
                            
# (3)
                        # Generate an unsigned char array using xxd
                        # Append to the following path
                        var_char = f"p{proto}{reqresp}M{message}S{set_fn}_char"
                        subprocess.run(f"cp {hcb_dir+selected_file} {var_char}", shell=True)
                        subprocess.run(f"xxd -i {var_char} >> {header_path}", shell=True)
                        subprocess.run(f"rm {var_char}", shell=True)
                        # Convert the unsigned char array to a string by adding the following line
                        #line = f"std::string {var}(reinterpret_cast<const char*>({var_char}, {var_char} + sizeof({var_char})/sizeof({var_char}[0])));\n"
                        line = f"std::string {var}(reinterpret_cast<const char*>({var_char}), sizeof({var_char}));\n"
                        with open(header_path, 'a') as file:
                                file.write(line)
    # Endif
                with open(header_path, 'a') as file:
                        file.write('#endif\n') 

# ----------------------------------
print("For responses, create a one giant file that includes all HCB files")
# For responses, create a one giant file that includes all HCB files
# The file is fleetbench/rpc/protos/mergedString.h
mergedString_h = 'protos/mergedString.h'
merged = 'merged'

if os.path.isfile(merged):
        subprocess.run(f"rm merged", shell=True)
if os.path.isfile(mergedString_h):
        subprocess.run(f"rm {mergedString_h}", shell=True)      

for file in os.listdir(hcb_dir):
        if not file.endswith('.comp'): 
                subprocess.run(f"cat {hcb_dir+file} >> merged", shell=True)
subprocess.run(f"xxd -i merged > {mergedString_h}", shell=True)
subprocess.run(f"rm merged", shell=True)

line = f"std::string mergedString(reinterpret_cast<char*>(merged), sizeof(merged));"
with open(mergedString_h, 'a') as f:
        f.write(line)

