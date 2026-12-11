# Insert the uartlog path from a firemarshal run.
# ex) logpath = '/.../chipyard/software/firemarshal/runOutput/proto-measure-launch-.../proto-measure/uartlog'

# Script to read a file and store numbers from "took:" lines in two separate lists
def read_and_process_file(filename):
	odd_list = []
	even_list = []

	with open(filename, 'r') as file:
		order = 1  # Start with 1 for the first occurrence
		for line in file:
			if "took:" in line:
				try:
					# Split the line by spaces and find the index of "took:"
					parts = line.split()
					if "took:" in parts:
						index = parts.index("took:") + 1  # Get the index of the token after "took:"
						if index < len(parts):
							token = parts[index]  # Get the token
							number = float(token)  # Convert the token to a double

							# Store the number in the appropriate list based on its order
							if order % 2 == 1:
									odd_list.append(number)
							else:
									even_list.append(number)

							order += 1  # Increment the order for the next match
				except (ValueError, IndexError):
					print(f"Warning: Could not process line: {line.strip()}")

	return odd_list, even_list

def average_groups_of_five(numbers_list):
	averages = []
	for i in range(0, len(numbers_list), 5):
		group = numbers_list[i:i+5]  # Take a slice of 5 elements
		if len(group) == 5:  # Only average if the group has exactly 5 elements
			avg = sum(group) / 5
			averages.append(avg)
	return averages

odd_numbers, even_numbers = read_and_process_file(logpath)
comp_time = average_groups_of_five(odd_numbers)
decomp_time = average_groups_of_five(even_numbers)
