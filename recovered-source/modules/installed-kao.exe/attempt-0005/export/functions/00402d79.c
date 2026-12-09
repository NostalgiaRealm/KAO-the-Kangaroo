/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d79 thunk_FUN_0047c200
 * Signature and identifiers may be inferred. Body: 00402d79-00402d7d
 * Decompiler message: 
 */

void thunk_FUN_0047c200(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  float10 fVar3;
  
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[3] = (float)((float10)5.0 - fVar3 * (float10)10.0);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[4] = (float)(fVar3 * (float10)8.0 + (float10)5.0);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[6] = 0;
  param_1[7] = 0xbe6147ae;
  param_1[8] = 0;
  param_1[5] = (float)((float10)5.0 - fVar3 * (float10)10.0);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)(fVar3 * (float10)2.4000000953674316 + (float10)0.5);
  thunk_FUN_004991f0();
  iVar1 = __ftol();
  if (iVar1 != 0) {
    if ((iVar1 != 1) && (iVar1 != 2)) {
      thunk_FUN_004991f0();
      thunk_FUN_004991f0();
    }
    thunk_FUN_004991f0();
  }
  param_1[0x11] = 0xffffffff;
  if (param_1[0x15] == -1) {
    thunk_FUN_004991f0();
    uVar2 = __ftol();
    switch(uVar2) {
    default:
      uVar2 = DAT_0057fdc8;
      break;
    case 1:
      uVar2 = DAT_0057fdd0;
      break;
    case 2:
      uVar2 = DAT_0057fde8;
      break;
    case 3:
      uVar2 = DAT_0057fdf0;
    }
    param_1[0x16] = 1;
    iVar1 = thunk_FUN_00496250(param_2[0x13],uVar2);
    param_1[0x15] = iVar1;
    *(undefined4 *)(iVar1 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}

