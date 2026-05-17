#!/usr/bin/env bash

_anartenv_list_commands() {
  command anartenv commands 2>/dev/null
}

_anartenv_list_envs() {
  [[ -n "${ANARTENV_ROOT:-}" && -d "${ANARTENV_ROOT}/envs" ]] || return 0
  command ls -1 "${ANARTENV_ROOT}/envs" 2>/dev/null
}

_anartenv_completion() {
  local cur cmd
  cur="${COMP_WORDS[COMP_CWORD]}"
  cmd="${COMP_WORDS[1]:-}"

  if [[ ${COMP_CWORD} -eq 1 ]]; then
    COMPREPLY=( $(compgen -W "$(_anartenv_list_commands)" -- "${cur}") )
    return 0
  fi

  case "${cmd}" in
    shell|default|info|doctor)
      COMPREPLY=( $(compgen -W "$(_anartenv_list_envs)" -- "${cur}") )
      return 0
      ;;
    *)
      COMPREPLY=()
      return 0
      ;;
  esac
}

complete -F _anartenv_completion artenv
