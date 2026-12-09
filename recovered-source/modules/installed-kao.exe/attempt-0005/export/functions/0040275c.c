/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040275c thunk_FUN_0044ecc0
 * Signature and identifiers may be inferred. Body: 0040275c-00402760
 * Decompiler message: 
 */

char * thunk_FUN_0044ecc0(int param_1)

{
  if (param_1 < -0x7ffbfdf7) {
    if (param_1 == -0x7ffbfdf8) {
      return s_DIERR_EFFECTPLAYING_004d3bd4;
    }
    if (param_1 < -0x7ffbfdfe) {
      if (param_1 == -0x7ffbfdff) {
        return s_DIERR_DEVICEFULL_004d3c80;
      }
      if (param_1 < -0x7ffbfeef) {
        if (param_1 == -0x7ffbfef0) {
          return s_DIERR_NOAGGREGATION_004d3cc8;
        }
        if (param_1 == -0x7fffbfff) {
          return s_DIERR_UNSUPPORTED_004d3ce0;
        }
        if (param_1 == -0x7fffbffe) {
          return s_DIERR_NOINTERFACE_004d3cf8;
        }
        if (param_1 == -0x7fffbffb) {
          return s_DIERR_GENERIC_004d3d10;
        }
      }
      else {
        if (param_1 == -0x7ffbfeac) {
          return s_DIERR_DEVICENOTREG_004d3c94;
        }
        if (param_1 == -0x7ffbfe00) {
          return s_DIERR_INSUFFICIENTPRIVS_004d3cac;
        }
      }
    }
    else {
      switch(param_1) {
      case -0x7ffbfdfe:
        return s_DIERR_MOREDATA_004d3c6c;
      case -0x7ffbfdfd:
        return s_DIERR_NOTDOWNLOADED_004d3c54;
      case -0x7ffbfdfc:
        return s_DIERR_HASEFFECTS_004d3c40;
      case -0x7ffbfdfb:
        return s_DIERR_NOTEXCLUSIVEACQUIRED_004d3c20;
      case -0x7ffbfdfa:
        return s_DIERR_INCOMPLETEEFFECT_004d3c04;
      case -0x7ffbfdf9:
        return s_DIERR_NOTBUFFERED_004d3bec;
      }
    }
  }
  else if (param_1 < -0x7ff8ffa8) {
    if (param_1 == -0x7ff8ffa9) {
      return s_DIERR_INVALIDPARAM_004d3b2c;
    }
    switch(param_1) {
    case -0x7ff8fffe:
      return s_DIERR_NOTFOUND_004d3bc0;
    case -0x7ff8fffb:
      return s_DIERR_OTHERAPPHASPRIO_004d3b70;
    case -0x7ff8fff4:
      return s_DIERR_NOTACQUIRED_004d3b44;
    case -0x7ff8fff2:
      return s_DIERR_OUTOFMEMORY_004d3ba8;
    case -0x7ff8ffeb:
      return s_DIERR_NOTINITIALIZED_004d3b8c;
    case -0x7ff8ffe2:
      return s_DIERR_INPUTLOST_004d3b5c;
    }
  }
  else if (param_1 < -0x7ff8fb81) {
    if (param_1 == -0x7ff8fb82) {
      return s_DIERR_OLDDIRECTINPUTVERSION_004d3adc;
    }
    if (param_1 == -0x7ff8ff89) {
      return s_DIERR_BADDRIVERVER_004d3b00;
    }
    if (param_1 == -0x7ff8ff56) {
      return s_DIERR_ACQUIRED_004d3b18;
    }
  }
  else {
    if (param_1 == -0x7ff8fb7f) {
      return s_DIERR_BETADIRECTINPUTVERSION_004d3a78;
    }
    if (param_1 == -0x7ff8fb21) {
      return s_DIERR_ALREADYINITIALIZED_004d3a9c;
    }
  }
  FUN_004b364e(&DAT_0055a670,s_Unknown_error__Code_0x_08X_004d3abc,param_1);
  return &DAT_0055a670;
}

