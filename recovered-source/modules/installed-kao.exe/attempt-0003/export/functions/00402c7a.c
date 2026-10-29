/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402c7a reviewed_ilt_target_004a6bf0
 * Signature and identifiers may be inferred. Body: 00402c7a-00402c7e
 * Decompiler message: 
 */

undefined4
reviewed_ilt_target_004a6bf0(undefined4 param_1,uint param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (0xf < param_2) {
    if (param_2 == 0x1c) {
switchD_004a6c0f_caseD_6:
      if ((param_3 != 1) && (param_3 != 2)) {
        DAT_0063551c = 0;
        thunk_FUN_004a4d50();
        thunk_FUN_0044df90();
        return 0;
      }
      if ((DAT_00635534 == 0) && (DAT_005ccdd4 != 0)) {
        (*DAT_005ccdb8)();
      }
      thunk_FUN_004a4dc0();
      DAT_0063551c = 1;
      thunk_FUN_0044df90();
      goto switchD_004a6c0f_caseD_1;
    }
    if (param_2 == 0x20) {
      if ((DAT_004dfb5c != 0) && ((DAT_0063551c == 0 || (DAT_00635520 != 0)))) {
        uVar1 = CallDLL(param_1,0x20,param_3,param_4);
        return uVar1;
      }
      CallDLL(0);
      return 0;
    }
    if (param_2 == 0x112) {
      if (param_3 == 0xf100) {
        return 0;
      }
      uVar1 = CallDLL(param_1,0x112,param_3,param_4);
      return uVar1;
    }
switchD_004a6c0f_caseD_4:
    uVar1 = CallDLL(param_1,param_2,param_3,param_4);
    return uVar1;
  }
  if (param_2 == 0xf) {
LAB_004a6c97:
    if (DAT_004dfb54 == 0) {
      uVar1 = CallDLL(param_1,0xf,param_3,param_4);
      return uVar1;
    }
    if ((DAT_005ccdd4 != 0) && (DAT_00635520 != 0)) {
      if (DAT_0063551c != 0) {
        (*DAT_005ccd54)();
        return 0;
      }
      if (DAT_004d2d54 == 0) {
        thunk_FUN_00448d60();
        thunk_FUN_00449690(1,0);
        return 0;
      }
    }
  }
  else {
    switch(param_2) {
    case 1:
switchD_004a6c0f_caseD_1:
      thunk_FUN_0044df90();
      break;
    case 2:
      thunk_FUN_0044ba10(0);
      DAT_005581a0 = 1;
      CallDLL(0);
      FUN_004b4287();
      goto LAB_004a6c97;
    default:
      goto switchD_004a6c0f_caseD_4;
    case 5:
      if ((param_3 == 4) || (param_3 == 1)) {
        DAT_0063551c = 0;
        thunk_FUN_004a4d50();
      }
      else {
        if ((DAT_00635534 == 0) && (DAT_005ccdd4 != 0)) {
          (*DAT_005ccdb8)();
        }
        thunk_FUN_004a4dc0();
        DAT_0063551c = 1;
      }
    case 3:
      if (DAT_005ccdd4 != 0) {
        (*DAT_005ccd54)();
        return 0;
      }
      break;
    case 6:
      goto switchD_004a6c0f_caseD_6;
    }
  }
  return 0;
}

