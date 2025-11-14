# Useful Tips
## Change the workspace root folder

![step1](assets/1.png)
![step2](assets/2.png)

## copy from `startercode` to `work` the src and sample_tests files (**warning: override existing src and sample_tests files.**)

```bash
cp -r /voc/startercode/sample_tests /voc/work/
```

```bash
cp -r /voc/startercode/src /voc/work/
```

## VS Code Debugging Tools
1. Terminal>Run Build Task...(ctrl/cmd+shift+B), and select the build task to run. The compiled apps will be at `/voc/work/outDebug/`
2. Open `/voc/.vscode/launch.json` and change the `"stdio"` config for different testcases (`["input path", null, null]`).
The default configuration uses the #00 testcases:
```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "type": "lldb",
            "request": "launch",
            "name": "Debug better-hash-table-app",
            "program": "${workspaceFolder}/work/outDebug/better-hash-table-app",
            "args": [],
            "cwd": "${workspaceFolder}/work/src"
        },
        {
            "type": "lldb",
            "request": "launch",
            "name": "Debug bloom-filter-app",
            "program": "${workspaceFolder}/work/outDebug/bloom-filter-app",
            "args": [],
            "cwd": "${workspaceFolder}/work/src"
        },
        {
            "type": "lldb",
            "request": "launch",
            "name": "Debug palindrome-protocol-app",
            "program": "${workspaceFolder}/work/outDebug/palindrome-protocol-app",
            "args": [],
            "cwd": "${workspaceFolder}/work/src",
            "stdio": ["/voc/startercode/sample_tests/input/palindrome_example1.txt", null, null]
        },
        {
            "type": "lldb",
            "request": "launch",
            "name": "Debug prob-firewall-app",
            "program": "${workspaceFolder}/work/outDebug/prob-firewall-app",
            "args": [],
            "cwd": "${workspaceFolder}/work/src",
            "stdio": ["/voc/startercode/sample_tests/input/firewall_test1.txt", null, null]
        }
    ]
}
```

3. Click the 'Run and Debug' panel on the left (ctrl/cmd+shift+D). Select the app to debug. If asked to install the CodeLLDB extension, install it and re-open the VS Code interface.


![debug1](assets/3.png)


You can add breakpoints to the .hpp files and inspect variables.
![debug2](assets/4.png)