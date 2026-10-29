/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402ca2 thunk_FUN_0042bf60
 * Signature and identifiers may be inferred. Body: 00402ca2-00402ca6
 * Decompiler message: 
 */

uint thunk_FUN_0042bf60(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(int *)(*param_1 + 0x10c) != 0) && (DAT_00557d3c != 0)) {
    return *param_1;
  }
  if ((param_1[0xbf] == 0) ||
     (uVar2 = param_1[0xc0], param_1[0xc0] = uVar2 + 1, uVar2 + 1 < param_1[0xbf])) {
    uVar2 = param_1[0xbe] + 1;
    param_1[0xbc] = param_1[0xbc] + 1;
    param_1[0xbe] = uVar2;
  }
  else {
    param_1[0xbc] = param_1[0xbe];
    uVar2 = param_1[0xbe] + 1;
    param_1[0xc0] = 0;
    param_1[0xbf] = 0;
    param_1[0xbb] = param_1[0xbd];
    param_1[0xbe] = uVar2;
  }
  if ((param_1[0xc1] != 0) && (uVar2 == param_1[param_1[0xbd] * 6 + 8])) {
    param_1[0xc1] = 0;
  }
  if ((param_1[0xbf] != 0) ||
     ((param_1[0xc1] != 0 && ((param_1[0xfe] == 0 || (param_1[param_1[0xf7] * 6 + 0xb] == 0))))))
  goto LAB_0042c296;
  uVar2 = -(uint)(param_1[0xf8] != 0) & 7;
  if (param_1[uVar2 * 6 + 0x2d] == 0) {
    param_1[0x100] = (uint)(param_1[0xfb] == 0);
  }
  if (param_1[uVar2 * 6 + 0x27] == 0) {
    param_1[0xff] = (uint)(param_1[0xfa] == 0);
  }
  if (param_1[0xf9] == 0) {
    if ((param_1[0xfe] == 0) || (param_1[param_1[0xf7] * 6 + 0xb] == 0)) {
      if (param_1[0x101] == 0) {
        iVar4 = 4;
      }
      else {
        uVar3 = param_1[0xf7] % 7;
        if ((uVar3 == 6) && (param_1[0xfa] != 0)) {
          iVar4 = 5;
        }
        else if ((uVar3 == 5) && (param_1[0xfb] != 0)) {
          iVar4 = 6;
        }
        else if ((param_1[0xfa] == 0) || (param_1[0xff] != 0)) {
          if ((param_1[0xfb] == 0) || (param_1[0x100] != 0)) {
            if (uVar3 == 3) {
LAB_0042c161:
              iVar4 = 3;
            }
            else if (((param_1[0xfa] == 0) || (uVar3 == 5)) || (uVar3 == 4)) {
              if (((param_1[0xfb] == 0) || (uVar3 == 6)) || (iVar4 = 6, uVar3 == 4))
              goto LAB_0042c161;
            }
            else {
              iVar4 = 5;
            }
          }
          else {
            iVar4 = 6;
          }
        }
        else {
          iVar4 = 5;
        }
      }
    }
    else {
      iVar4 = 0xe;
      uVar2 = 0;
    }
  }
  else {
    iVar4 = 0;
  }
  uVar3 = param_1[0xf7];
  if (uVar3 == 0) {
    if (iVar4 != 0) {
      iVar4 = 1;
    }
  }
  else if ((uVar3 != 2) && (iVar4 == 0)) {
    iVar4 = 2;
  }
  uVar1 = iVar4 + uVar2;
  if (uVar3 != uVar1) {
    param_1[0x12f] = param_1[uVar1 * 6 + 10];
  }
  if ((param_1[(uVar3 * 3 + 3) * 2] == param_1[(uVar1 * 3 + 3) * 2]) && (iVar4 != uVar2 + 2)) {
    param_1[0xf7] = uVar1;
    goto LAB_0042c265;
  }
  param_1[0xbe] = 0;
  param_1[0xbd] = uVar1;
  uVar3 = param_1[uVar3 * 6 + 7];
  param_1[0xbf] = uVar3;
  if (uVar3 == 0) {
    uVar3 = param_1[uVar1 * 6 + 8];
    param_1[0xbb] = uVar1;
    param_1[0xbe] = (uint)(1 % (ulonglong)uVar3);
    param_1[0xbc] = 0;
  }
  param_1[0xc0] = 0;
  param_1[0xf7] = uVar1;
  if ((iVar4 == 1) || (iVar4 == 2)) {
LAB_0042c25b:
    param_1[0xc1] = 1;
  }
  else {
    if (iVar4 == 5) {
      if (param_1[uVar2 * 6 + 0x27] == 0) {
        param_1[0xc1] = 0;
        goto LAB_0042c265;
      }
      goto LAB_0042c25b;
    }
    if (iVar4 == 6) {
      if (param_1[uVar2 * 6 + 0x2d] != 0) goto LAB_0042c25b;
      param_1[0xc1] = 0;
    }
    else {
      if (iVar4 == 0xe) goto LAB_0042c25b;
      param_1[0xc1] = 0;
    }
  }
LAB_0042c265:
  param_1[0x100] = param_1[0xfb];
  param_1[0xff] = param_1[0xfa];
  if (iVar4 == 5) {
    param_1[0x100] = 0;
  }
  else if (iVar4 == 6) {
    param_1[0xff] = 0;
  }
LAB_0042c296:
  uVar2 = param_1[0xbe];
  param_1[0xbc] = param_1[0xbc] % param_1[param_1[0xbb] * 6 + 8];
  uVar3 = param_1[param_1[0xbd] * 6 + 8];
  param_1[0xbe] = uVar2 % uVar3;
  return uVar2 / uVar3;
}

