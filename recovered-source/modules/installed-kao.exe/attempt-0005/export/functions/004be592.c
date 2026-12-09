/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004be592 FUN_004be592
 * Signature and identifiers may be inferred. Body: 004be592-004be84a
 * Decompiler message: 
 */

uint FUN_004be592(undefined4 param_1,uint param_2,uint param_3,uint param_4)

{
  byte *pbVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  bool bVar8;
  undefined4 *puVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 local_20;
  undefined4 local_1c;
  uint local_18;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  byte local_5;
  
  bVar8 = (param_2 & 0x80) == 0;
  local_20 = 0xc;
  local_1c = 0;
  if (bVar8) {
    local_5 = 0;
  }
  else {
    local_5 = 0x10;
  }
  local_18 = (uint)bVar8;
  if (((param_2 & 0x8000) == 0) && (((param_2 & 0x4000) != 0 || (DAT_00647e34 != 0x8000)))) {
    local_5 = local_5 | 0x80;
  }
  uVar2 = param_2 & 3;
  if (uVar2 == 0) {
    local_10 = 0x80000000;
  }
  else if (uVar2 == 1) {
    local_10 = 0x40000000;
  }
  else {
    if (uVar2 != 2) {
      DAT_00647bbc = 0x16;
      DAT_00647bc0 = 0;
      return 0xffffffff;
    }
    local_10 = 0xc0000000;
  }
  if (param_3 == 0x10) {
    local_14 = 0;
  }
  else if (param_3 == 0x20) {
    local_14 = 1;
  }
  else if (param_3 == 0x30) {
    local_14 = 2;
  }
  else {
    if (param_3 != 0x40) {
      DAT_00647bbc = 0x16;
      DAT_00647bc0 = 0;
      return 0xffffffff;
    }
    local_14 = 3;
  }
  uVar2 = param_2 & 0x700;
  if (uVar2 < 0x401) {
    if ((uVar2 == 0x400) || (uVar2 == 0)) {
      local_c = 3;
    }
    else if (uVar2 == 0x100) {
      local_c = 4;
    }
    else {
      if (uVar2 == 0x200) goto LAB_004be6b0;
      if (uVar2 != 0x300) {
        DAT_00647bbc = 0x16;
        DAT_00647bc0 = 0;
        return 0xffffffff;
      }
      local_c = 2;
    }
  }
  else {
    if (uVar2 != 0x500) {
      if (uVar2 == 0x600) {
LAB_004be6b0:
        local_c = 5;
        goto LAB_004be6c0;
      }
      if (uVar2 != 0x700) {
        DAT_00647bbc = 0x16;
        DAT_00647bc0 = 0;
        return 0xffffffff;
      }
    }
    local_c = 1;
  }
LAB_004be6c0:
  uVar2 = 0x80;
  if (((param_2 & 0x100) != 0) && ((~DAT_00647bc4 & param_4 & 0x80) == 0)) {
    uVar2 = 1;
  }
  if ((param_2 & 0x40) != 0) {
    uVar2 = uVar2 | 0x4000000;
    local_10 = CONCAT13(local_10._3_1_,0x10000);
  }
  if ((param_2 & 0x1000) != 0) {
    uVar2 = uVar2 | 0x100;
  }
  if ((param_2 & 0x20) == 0) {
    if ((param_2 & 0x10) != 0) {
      uVar2 = uVar2 | 0x10000000;
    }
  }
  else {
    uVar2 = uVar2 | 0x8000000;
  }
  uVar3 = FUN_004be31b();
  if (uVar3 == 0xffffffff) {
    DAT_00647bc0 = 0;
    DAT_00647bbc = 0x18;
  }
  else {
    uVar11 = 0;
    puVar9 = &local_20;
    uVar6 = local_10;
    iVar7 = local_14;
    uVar10 = local_c;
    iVar4 = CallDLL(param_1,local_10,local_14,puVar9,local_c,uVar2,0);
    if (iVar4 != -1) {
      iVar5 = CallDLL(iVar4);
      if (iVar5 != 0) {
        if (iVar5 == 2) {
          local_5 = local_5 | 0x40;
        }
        else if (iVar5 == 3) {
          local_5 = local_5 | 8;
        }
        FUN_004be3b0(uVar3,iVar4);
        iVar7 = (uVar3 & 0x1f) * 8;
        param_1._3_1_ = local_5 & 0x48;
        *(byte *)((&DAT_006494a0)[(int)uVar3 >> 5] + 4 + iVar7) = local_5 | 1;
        if ((((local_5 & 0x48) == 0) && ((local_5 & 0x80) != 0)) && ((param_2 & 2) != 0)) {
          local_14 = FUN_004b9a00(uVar3,0xffffffff,2);
          if (local_14 == -1) {
            if (DAT_00647bc0 != 0x83) {
LAB_004be821:
              FUN_004b9425(uVar3);
              return 0xffffffff;
            }
          }
          else {
            param_3 = param_3 & 0xffffff;
            iVar4 = FUN_004bc99c(uVar3,(int)&param_3 + 3,1);
            if ((((iVar4 == 0) && (param_3._3_1_ == '\x1a')) &&
                (iVar4 = FUN_004c046f(uVar3,local_14), iVar4 == -1)) ||
               (iVar4 = FUN_004b9a00(uVar3,0,0), iVar4 == -1)) goto LAB_004be821;
          }
        }
        if (param_1._3_1_ != 0) {
          return uVar3;
        }
        if ((param_2 & 8) != 0) {
          pbVar1 = (byte *)((&DAT_006494a0)[(int)uVar3 >> 5] + 4 + iVar7);
          *pbVar1 = *pbVar1 | 0x20;
          return uVar3;
        }
        return uVar3;
      }
      CallDLL(iVar4);
    }
    uVar6 = CallDLL(param_1,uVar6,iVar7,puVar9,uVar10,uVar2,uVar11);
    FUN_004bcb92(uVar6);
  }
  return 0xffffffff;
}

