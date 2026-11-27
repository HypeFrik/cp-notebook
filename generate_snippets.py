import os
import sys


SOURCE_DIR = os.path.join('.', 'source')
REPLACING_KEYS = [
    ['\\', '\\\\'],
    ['\"', '\\\"'],
    ['\t', '\\t'],
    ['\n', '\\n']
]


def convert(input_path: str, input_filename: str, output_list: list) -> None:
    snippet_name = input_filename
    if '_' in snippet_name:
        snippet_name = snippet_name.split('_')[1]
    if '.' in snippet_name:
        snippet_name = '.'.join(snippet_name.split('.')[:-1])

    prefix = (
        snippet_name
        .lower()
        .replace(' ', '_')
        .replace('(', '')
        .replace(')', '')
        .replace('.', '_')
        .replace("'", '')
    )

    with open(input_path, 'r', encoding='utf-8') as input_file:
        body = ''
        for line in input_file:
            for key in REPLACING_KEYS:
                old, new = key
                line = line.replace(old, new)
            body += line
    
    output_list.append(
f'''
    "{snippet_name}": {{
        "prefix": "{prefix}",
        "body": "{body}",
    }},
'''
    )


def main():
    outputs = []
    for root, _, filenames in os.walk(SOURCE_DIR):
        for filename in filenames:
            convert(os.path.join(root, filename), filename, outputs)

    output_filename = sys.argv[1]
    with open(output_filename, 'w', encoding='utf-8') as output_file:
        output_file.write(''.join(outputs))


if __name__ == '__main__':
    main()