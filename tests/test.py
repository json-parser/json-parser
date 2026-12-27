#!/usr/bin/env python3

# See bindings/python for the python jsonparser module

import jsonparser
import json
import glob

passed = "\033[92mPassed\033[0m"
failed = "\033[91mFailed\033[0m"

# Strict JSON tests
#
for i, test in enumerate(open(file).read()
                         for file in sorted(glob.glob('valid*.json'))):

    try:
        jsonparser.decode(test)
    except jsonparser.JSONException as error:
        print(f'valid/{i}: Failed with error: {error}')
        continue

    py_decoded = json.loads(test)
    py_reencoded = json.dumps(py_decoded)

    try:
        reencoded = jsonparser.decode(py_reencoded)
    except jsonparser.JSONException as error:
        print(f'valid/{i}: Failed on re-encoded version with error: {error}')
        continue

    if reencoded != py_decoded:
        print(f'valid/{i}: {failed}:\n\n{test}\n\nbecame\n\n{reencoded}\n')
    else:
        print(f'valid/{i}: {passed}')

for i, test in enumerate(open(file).read()
                         for file in sorted(glob.glob('invalid*.json'))):

    try:
        jsonparser.decode(test)
    except jsonparser.JSONException as error:
        print(f'invalid/{i}: {passed}: {error}')
        continue

    print(f'invalid/{i}: {failed} (parsing succeeded and shouldn\'t have)')


# Extension tests
#
for i, test in enumerate(open(file).read()
                         for file in sorted(glob.glob('ext-valid*.json'))):

    try:
        decoded = jsonparser.decode(test)
        print(f'ext-valid/{i}: {passed}: {json.dumps(decoded)}')
    except jsonparser.JSONException as error:
        print(f'ext-valid/{i}: Failed with error: {error}')
        continue

for i, test in enumerate(open(file).read()
                         for file in sorted(glob.glob('ext-invalid*.json'))):

    try:
        jsonparser.decode(test)
    except jsonparser.JSONException as error:
        print(f'ext-invalid/{i}: {passed}: {error}')
        continue

    print (f'ext-invalid/{i}: {failed} (parsing succeeded and shouldn\'t have)')
