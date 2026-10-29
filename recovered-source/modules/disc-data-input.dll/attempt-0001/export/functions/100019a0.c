/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100019a0 FUN_100019a0
 * Signature and identifiers may be inferred. Body: 100019a0-10001b04
 * Decompiler message: 
 */

char * __cdecl FUN_100019a0(int param_1)

{
  if (param_1 < -0x7ffbfdf7) {
    if (param_1 == -0x7ffbfdf8) {
      return s_DIERR_EFFECTPLAYING_10009470;
    }
    if (param_1 < -0x7ffbfdfe) {
      if (param_1 == -0x7ffbfdff) {
        return s_DIERR_DEVICEFULL_10009504;
      }
      if (param_1 < -0x7ffbfeef) {
        if (param_1 == -0x7ffbfef0) {
          return s_DIERR_NOAGGREGATION_10009544;
        }
        if (param_1 == -0x7fffbfff) {
          return s_DIERR_UNSUPPORTED_10009558;
        }
        if (param_1 == -0x7fffbffe) {
          return s_DIERR_NOINTERFACE_1000956c;
        }
        if (param_1 == -0x7fffbffb) {
          return s_DIERR_GENERIC_10009580;
        }
      }
      else {
        if (param_1 == -0x7ffbfeac) {
          return s_DIERR_DEVICENOTREG_10009518;
        }
        if (param_1 == -0x7ffbfe00) {
          return s_DIERR_INSUFFICIENTPRIVS_1000952c;
        }
      }
    }
    else {
      switch(param_1) {
      case -0x7ffbfdfe:
        return s_DIERR_MOREDATA_100094f4;
      case -0x7ffbfdfd:
        return s_DIERR_NOTDOWNLOADED_100094e0;
      case -0x7ffbfdfc:
        return s_DIERR_HASEFFECTS_100094cc;
      case -0x7ffbfdfb:
        return s_DIERR_NOTEXCLUSIVEACQUIRED_100094b0;
      case -0x7ffbfdfa:
        return s_DIERR_INCOMPLETEEFFECT_10009498;
      case -0x7ffbfdf9:
        return s_DIERR_NOTBUFFERED_10009484;
      }
    }
  }
  else if (param_1 < -0x7ff8ffa8) {
    if (param_1 == -0x7ff8ffa9) {
      return s_DIERR_INVALIDPARAM_100093e4;
    }
    switch(param_1) {
    case -0x7ff8fffe:
      return s_DIERR_NOTFOUND_10009460;
    case -0x7ff8fffb:
      return s_DIERR_OTHERAPPHASPRIO_1000941c;
    case -0x7ff8fff4:
      return s_DIERR_NOTACQUIRED_100093f8;
    case -0x7ff8fff2:
      return s_DIERR_OUTOFMEMORY_1000944c;
    case -0x7ff8ffeb:
      return s_DIERR_NOTINITIALIZED_10009434;
    case -0x7ff8ffe2:
      return s_DIERR_INPUTLOST_1000940c;
    }
  }
  else if (param_1 < -0x7ff8fb81) {
    if (param_1 == -0x7ff8fb82) {
      return s_DIERR_OLDDIRECTINPUTVERSION_100093a4;
    }
    if (param_1 == -0x7ff8ff89) {
      return s_DIERR_BADDRIVERVER_100093c0;
    }
    if (param_1 == -0x7ff8ff56) {
      return s_DIERR_ACQUIRED_100093d4;
    }
  }
  else {
    if (param_1 == -0x7ff8fb7f) {
      return s_DIERR_BETADIRECTINPUTVERSION_1000934c;
    }
    if (param_1 == -0x7ff8fb21) {
      return s_DIERR_ALREADYINITIALIZED_1000936c;
    }
  }
  FUN_10003212(&DAT_1000a3e8,(byte *)s_Unknown_error__Code_0x_08X_10009388);
  return &DAT_1000a3e8;
}

