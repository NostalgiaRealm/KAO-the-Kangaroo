/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040242d reviewed_ilt_target_0049cfb0
 * Signature and identifiers may be inferred. Body: 0040242d-00402431
 * Decompiler message: 
 */

void reviewed_ilt_target_0049cfb0(int param_1)

{
  if (param_1 < -0x7787ffcd) {
    if (param_1 == -0x7787ffce) {
LAB_0049d0e0:
      thunk_FUN_0042ec60(s_DSERR_INVALIDCALL_004df3a0);
LAB_0049d0ed:
      thunk_FUN_0042ec60(s_INVALIDPARAM_004df390);
LAB_0049d0fa:
      thunk_FUN_0042ec60(s_DSERR_NOAGGREGATION_004df378);
LAB_0049d107:
      thunk_FUN_0042ec60(s_DSERR_NODRIVER_004df364);
LAB_0049d114:
      thunk_FUN_0042ec60(s_DSERR_NOINTERFACE_004df34c);
LAB_0049d121:
      thunk_FUN_0042ec60(s_OTHERAPPHASPRIO_004df338);
LAB_0049d12e:
      thunk_FUN_0042ec60(s_DSERR_OUTOFMEMORY_004df320);
LAB_0049d13b:
      thunk_FUN_0042ec60(s_DSERR_PRIOLEVELNEEDED_004df304);
      goto LAB_0049d148;
    }
    if (-0x7ff8fff2 < param_1) {
      if (param_1 != -0x7ff8ffa9) {
        if (param_1 == -0x7787fff6) goto LAB_0049d092;
        if (param_1 != -0x7787ffe2) {
          thunk_FUN_0042ec60(s_UNKNOW_004df45c);
          return;
        }
        goto LAB_0049d0c6;
      }
      goto LAB_0049d0ed;
    }
    if (param_1 == -0x7ff8fff2) goto LAB_0049d12e;
    if (-0x7fffbffb < param_1) {
      if (param_1 != -0x7ffbfef0) {
        thunk_FUN_0042ec60(s_UNKNOW_004df45c);
        return;
      }
      goto LAB_0049d0fa;
    }
    if (param_1 == -0x7fffbffb) goto LAB_0049d0d3;
    if (param_1 != -0x7fffbfff) {
      if (param_1 != -0x7fffbffe) {
        thunk_FUN_0042ec60(s_UNKNOW_004df45c);
        return;
      }
      goto LAB_0049d114;
    }
  }
  else {
    if (param_1 < -0x7787ff69) {
      if (param_1 == -0x7787ff6a) {
LAB_0049d0b9:
        thunk_FUN_0042ec60(s_DSERR_BUFFERLOST_004df3e4);
LAB_0049d0c6:
        thunk_FUN_0042ec60(s_DSERR_CONTROLUNAVAIL_004df3c8);
LAB_0049d0d3:
        thunk_FUN_0042ec60(s_DSERR_GENERIC_004df3b8);
        goto LAB_0049d0e0;
      }
      switch(param_1) {
      case -0x7787ffba:
        goto LAB_0049d13b;
      default:
        goto LAB_0049d162;
      case -0x7787ff9c:
LAB_0049d0ac:
        thunk_FUN_0042ec60(s_DSERR_BADFORMAT_004df3f8);
        goto LAB_0049d0b9;
      case -0x7787ff88:
        goto LAB_0049d107;
      case -0x7787ff7e:
        goto LAB_0049d09f;
      }
    }
    if (param_1 == -0x7787ff60) goto LAB_0049d121;
    if (param_1 != -0x7787ff56) {
      if (param_1 != 0) goto LAB_0049d162;
      thunk_FUN_0042ec60(s_Buffer_creation_ok___004df440);
LAB_0049d092:
      thunk_FUN_0042ec60(s_DSERR_ALLOCATED_004df42c);
LAB_0049d09f:
      thunk_FUN_0042ec60(s_DSERR_ALREADYINITIALIZED_004df40c);
      goto LAB_0049d0ac;
    }
LAB_0049d148:
    thunk_FUN_0042ec60(s_DSERR_UNINITIALIZED_004df2ec);
  }
  thunk_FUN_0042ec60(s_UNSUPORTED_004df2dc);
LAB_0049d162:
  thunk_FUN_0042ec60(s_UNKNOW_004df45c);
  return;
}

