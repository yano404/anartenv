anartenv
========

anartenv is the version and environment manager tool for [AnaROOT](https://ribf.riken.jp/RIBFDAQ/index.php?Tools%2FAnalysis%2FAnaroot).
anartenv enables you to switch multiple anaroot versions and analysis environment easily.

## Installation

```sh
git clone https://github.com/yano404/anartenv.git ~/.anartenv
```

## Setup

Add to your `.bashrc` or `.zshrc` :

```
export ANARTENV_ROOT="$HOME/.anartenv"
export PATH="$ANARTENV_ROOT/bin:$PATH"
eval "$(anartenv init -)"
```

Restart your shell.

```sh
exec $SHELL
```

Register anaroot:

```sh
anartenv register-version <version-name>
Enter the path to anaroot> /path/to/anaroot
Enter the path to root> /path/to/root
<version-name> was registered
```

Register analysis environment:

```sh
anartenv register-env <env-name>
Select the anaroot version
1) anaroot-vXXX
2) anaroot-vYYY
#? 2
anaroot-vYYY was selected
Enter the path to working directory> /path/to/analysis_directory
Use analogin? (y/n)> y
Enter the path to git repos (required)> /path/to/git_repos or URL of git repos
<env-name> was registered
```

## Shell Completions

`anartenv` provides shell completion for both bash and zsh.

### Bash

Source the completion script from your `.bashrc` :

```
source "${ANARTENV_ROOT}/completions/anartenv.bash"
```

### Zsh

Add the completions directory to fpath and initialize completion in your `.zshrc` :

```zsh
fpath=("${ANARTENV_ROOT}/completions" $fpath)
autoload -Uz compinit
compinit
```

## Commands

- `ls`                         : Print the environment list
- `versions`                   : Print the anaroot versions
- `version`                    : Print the current anaroot version
- `info [env]`                 : Print the detail information of environment
- `shell [env]`                : Set or show the activated environment in the current shell
- `default [env]`              : Set or show the default environment
- `init`                       : Configure the shell environment for anartenv
- `--version`                  : Show the version of anartenv
- `register-version <version>` : Register an anaroot version
- `register-env <env>`         : Register analysis environment
- `new <dir>`                  : Create the working directory using the templates
- `doctor [env|--all]`         : Diagnose a registered environment

### Examples

- `anartenv ls`

```
$ anartenv ls
  anadev
  e545
* e559
  h424
```

- `anartenv versions`

```
$ anartenv versions
* anaroot-e559
  anaroot-v4.6.2
  develop
```

- `anartenv version`

```
$ anartenv version
anaroot-e559
```

- `anartenv info`

```
- env: e559
- anaroot version: anaroot-e559
  - anaroot: /home/quser/local/anaroot/anaroot-e559
  - root: /home/quser/local/root/v6.26.10
- analysis directory: /home/yano/work/e559/ana
- working directory: /home/yano/work/e559/ana
- git repository:
- use analogin: NO
```

- `anartenv shell`

```
$ anartenv shell e559
$ echo $PATH
/home/quser/local/anaroot/anaroot-e559/bin:/home/quser/local/root/v6.26.10/bin:/home/yano/local/anartenv/libexec
$ anartenv shell anadev
$ echo $PATH
/home/yano/local/anaroot/develop/bin:/home/yano/local/root/v6.32.04/bin:/home/yano/local/anartenv/libexec
```

- `anartenv doctor`

```
anartenv doctor (checks the current environment)
anartenv doctor <env> (checks the specified environment)
anartenv doctor --all (checks all registered environments)
```

## License
Copyright (c) 2026 Takayuki YANO

The source code is licensed under the MIT License, see LICENSE.
