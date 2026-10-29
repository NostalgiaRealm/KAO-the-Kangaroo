/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040191f thunk_FUN_00467ce0
 * Signature and identifiers may be inferred. Body: 0040191f-00401923
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint thunk_FUN_00467ce0(int param_1)

{
  int *piVar1;
  int iVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  
  uVar7 = 0;
  if ((param_1 != 0) ||
     ((DAT_00566c74 == 0 &&
      (((DAT_00566c7c == 0 || (DAT_00566234 == 0)) ||
       (_DAT_00566bc4 = (DAT_00566b64 - _DAT_00578d00) * 0.25, _DAT_00566bc4 < 0.0)))))) {
    _DAT_00566bc4 = 0.0;
  }
  DAT_00566234 = DAT_00566c7c;
  _DAT_00578d00 = DAT_00566b64;
  if ((DAT_00566b70 == 0) || (DAT_00578d18 = DAT_00578d18 + 1, DAT_00578d18 < DAT_00566b70)) {
    DAT_00578d08 = DAT_00578d08 + 1;
  }
  else {
    DAT_00578d18 = 0;
    DAT_00566b70 = 0;
    DAT_00578d08 = DAT_00578d0c;
    DAT_005660a4 = DAT_005660ac;
  }
  DAT_00578d0c = DAT_00578d0c + 1;
  if ((DAT_00578ddc != 0) && (DAT_00578d0c == (&DAT_00565d5c)[DAT_005660ac])) {
    DAT_00578ddc = 0;
  }
  iVar2 = *(int *)(DAT_00578de0 + 0x19c);
  if ((((DAT_00566bc0 == 0) && (DAT_00566bc8 == 0)) && (DAT_00565a80 == 0)) ||
     (*(int *)(iVar2 + 0x2c + *(int *)(iVar2 + 0x3dc) * 0x18) == 0)) {
    bVar3 = false;
  }
  else {
    if (DAT_00635758 != 0) {
      iVar9 = 0;
      iVar5 = DAT_0063575c;
      do {
        if (((*(byte *)(iVar9 + 0x40 + iVar5) & 0x20) != 0) &&
           (iVar4 = thunk_FUN_004a61d0(&DAT_00578d24,iVar9 + 0x20 + iVar5,iVar9 + 0x2c + iVar5),
           iVar5 = DAT_0063575c, iVar4 != 0)) {
          bVar3 = true;
          goto LAB_00467e4c;
        }
        uVar7 = uVar7 + 1;
        iVar9 = iVar9 + 0x4c;
      } while (uVar7 < DAT_00635758);
    }
    bVar3 = false;
LAB_00467e4c:
    bVar3 = !bVar3;
  }
  if ((DAT_00566b70 != 0) || ((DAT_00578ddc != 0 && (!bVar3)))) goto LAB_004680a4;
  uVar8 = ~-(uint)(param_1 != 0) & DAT_00566a1c;
  uVar7 = (DAT_00565914 != 2) - 1 & 7;
  iVar5 = iVar2 + uVar7 * 0x18;
  if (*(int *)(iVar5 + 0x21c) == 0) {
    DAT_005669cc = (uint)(DAT_00565c70 == 0);
  }
  if (*(int *)(iVar5 + 0x204) == 0) {
    DAT_00565aa8 = (uint)(DAT_00566bb4 == 0);
  }
  if (bVar3) {
    iVar5 = 0xe;
    uVar7 = 0;
  }
  else {
    iVar5 = 4;
    if (DAT_00566c74 < 4) {
      uVar6 = uVar8 % 7;
      if ((uVar6 == 6) && (DAT_00566bb4 != 0)) {
        iVar5 = 5;
      }
      else if ((uVar6 == 5) && (DAT_00565c70 != 0)) {
        iVar5 = 6;
      }
      else if ((DAT_00566bb4 == 0) || (DAT_00565aa8 != 0)) {
        if ((DAT_00565c70 == 0) || (DAT_005669cc != 0)) {
          if (uVar6 == 3) {
LAB_00467f82:
            iVar5 = 3;
          }
          else if (((DAT_00566bb4 == 0) || (uVar6 == 5)) || (uVar6 == 4)) {
            if (((DAT_00565c70 == 0) || (uVar6 == 6)) || (iVar5 = 6, uVar6 == 4)) goto LAB_00467f82;
          }
          else {
            iVar5 = 5;
          }
        }
        else {
          iVar5 = 6;
        }
      }
      else {
        iVar5 = 5;
      }
    }
  }
  if (uVar8 == 0) {
    if (iVar5 != 0) {
      iVar5 = 1;
    }
  }
  else if ((uVar8 != 2) && (iVar5 == 0)) {
    iVar5 = 2;
  }
  DAT_00566a1c = iVar5 + uVar7;
  piVar1 = (int *)(iVar2 + (DAT_00566a1c * 3 + 0x30) * 8);
  if ((*(int *)(iVar2 + (uVar8 * 3 + 0x30) * 8) == *piVar1) && (DAT_00566a1c != 1))
  goto LAB_00468072;
  DAT_00578d0c = 0;
  DAT_005660ac = *piVar1;
  DAT_00566b70 = *(uint *)(iVar2 + 0x184 + uVar8 * 0x18);
  DAT_00578d18 = 0;
  if (DAT_00566b70 == 0) {
    DAT_00578d0c = (uint)(1 % (ulonglong)*(uint *)(iVar2 + 0x188 + DAT_00566a1c * 0x18));
    DAT_00578d08 = 0;
    DAT_005660a4 = DAT_005660ac;
  }
  if ((iVar5 == 1) || (iVar5 == 2)) {
LAB_00468064:
    DAT_00578ddc = 1;
  }
  else {
    if (iVar5 == 5) {
      if (*(int *)(iVar2 + 0x204 + uVar7 * 0x18) == 0) {
        DAT_00578ddc = 0;
        goto LAB_00468072;
      }
      goto LAB_00468064;
    }
    if (iVar5 == 6) {
      if (*(int *)(iVar2 + 0x21c + uVar7 * 0x18) != 0) goto LAB_00468064;
      DAT_00578ddc = 0;
    }
    else {
      if (iVar5 == 0xe) goto LAB_00468064;
      DAT_00578ddc = 0;
    }
  }
LAB_00468072:
  DAT_005669cc = DAT_00565c70;
  DAT_00565aa8 = DAT_00566bb4;
  if (iVar5 == 5) {
    DAT_005669cc = 0;
  }
  else if (iVar5 == 6) {
    DAT_00565aa8 = 0;
  }
LAB_004680a4:
  DAT_00578d08 = DAT_00578d08 % (uint)(&DAT_00565d5c)[DAT_005660a4];
  uVar7 = DAT_00578d0c / (uint)(&DAT_00565d5c)[DAT_005660ac];
  DAT_00578d0c = DAT_00578d0c % (uint)(&DAT_00565d5c)[DAT_005660ac];
  return uVar7;
}

