/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000397f FUN_1000397f
 * Signature and identifiers may be inferred. Body: 1000397f-10003b00
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000397f(DWORD *param_1)

{
  bool bVar1;
  DWORD *pDVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  code *pcVar6;
  undefined4 *puVar7;
  DWORD local_10;
  DWORD local_c;
  
  bVar1 = false;
  if (param_1 == (DWORD *)0x2) {
    puVar7 = &DAT_1000a5c8;
    pcVar6 = DAT_1000a5c8;
LAB_10003a05:
    bVar1 = true;
    FUN_10004a73(1);
    pDVar2 = param_1;
  }
  else {
    if (((param_1 != (DWORD *)0x4) && (param_1 != (DWORD *)0x8)) && (param_1 != (DWORD *)0xb)) {
      if (param_1 == (DWORD *)0xf) {
        puVar7 = &DAT_1000a5d4;
        pcVar6 = DAT_1000a5d4;
      }
      else if (param_1 == (DWORD *)0x15) {
        puVar7 = &DAT_1000a5cc;
        pcVar6 = DAT_1000a5cc;
      }
      else {
        if (param_1 != (DWORD *)0x16) {
          return 0xffffffff;
        }
        puVar7 = &DAT_1000a5d0;
        pcVar6 = DAT_1000a5d0;
      }
      goto LAB_10003a05;
    }
    pDVar2 = FUN_100053b7();
    uVar3 = FUN_10003b01((int)param_1,pDVar2[0x14]);
    puVar7 = (undefined4 *)(uVar3 + 8);
    pcVar6 = (code *)*puVar7;
  }
  if (pcVar6 == (code *)0x1) {
    if (!bVar1) {
      return 0;
    }
    FUN_10004ad4(1);
    return 0;
  }
  if (pcVar6 == (code *)0x0) {
    if (bVar1) {
      FUN_10004ad4(1);
    }
                    /* WARNING: Subroutine does not return */
    __exit(3);
  }
  if (((param_1 == (DWORD *)0x8) || (param_1 == (DWORD *)0xb)) || (param_1 == (DWORD *)0x4)) {
    local_c = pDVar2[0x15];
    pDVar2[0x15] = 0;
    if (param_1 == (DWORD *)0x8) {
      local_10 = pDVar2[0x16];
      pDVar2[0x16] = 0x8c;
      goto LAB_10003a79;
    }
  }
  else {
LAB_10003a79:
    if (param_1 == (DWORD *)0x8) {
      if (DAT_10009bc0 < DAT_10009bc4 + DAT_10009bc0) {
        iVar4 = DAT_10009bc0 * 0xc;
        iVar5 = DAT_10009bc0;
        do {
          iVar4 = iVar4 + 0xc;
          *(undefined4 *)((pDVar2[0x14] - 4) + iVar4) = 0;
          iVar5 = iVar5 + 1;
        } while (iVar5 < DAT_10009bc4 + DAT_10009bc0);
      }
      goto LAB_10003ab7;
    }
  }
  *puVar7 = 0;
LAB_10003ab7:
  if (bVar1) {
    FUN_10004ad4(1);
  }
  if (param_1 == (DWORD *)0x8) {
    (*pcVar6)(8,pDVar2[0x16]);
  }
  else {
    (*pcVar6)(param_1);
    if ((param_1 != (DWORD *)0xb) && (param_1 != (DWORD *)0x4)) {
      return 0;
    }
  }
  pDVar2[0x15] = local_c;
  if (param_1 == (DWORD *)0x8) {
    pDVar2[0x16] = local_10;
  }
  return 0;
}

