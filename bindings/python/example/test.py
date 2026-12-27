import sys
sys.path.append('..')

import jsonparser

with open('test.json', 'r').read() as data:
    try:
        output = jsonparser.decode(data)
        print(output)
    except jsonparser.JSONException as e:
        print('Error -> %s' % e)
