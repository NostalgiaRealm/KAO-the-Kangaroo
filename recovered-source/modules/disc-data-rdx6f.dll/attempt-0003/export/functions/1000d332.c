/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000d332 FUN_1000d332
 * Signature and identifiers may be inferred. Body: 1000d332-1000d4b3
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000d332(DWORD *param_1)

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
    puVar7 = &DAT_100ded3c;
    pcVar6 = DAT_100ded3c;
LAB_1000d3b8:
    bVar1 = true;
    FUN_10009f7d(1);
    pDVar2 = param_1;
  }
  else {
    if (((param_1 != (DWORD *)0x4) && (param_1 != (DWORD *)&DAT_00000008)) &&
       (param_1 != (DWORD *)0xb)) {
      if (param_1 == (DWORD *)0xf) {
        puVar7 = &DAT_100ded48;
        pcVar6 = DAT_100ded48;
      }
      else if (param_1 == (DWORD *)0x15) {
        puVar7 = &DAT_100ded40;
        pcVar6 = DAT_100ded40;
      }
      else {
        if (param_1 != (DWORD *)0x16) {
          return 0xffffffff;
        }
        puVar7 = &DAT_100ded44;
        pcVar6 = DAT_100ded44;
      }
      goto LAB_1000d3b8;
    }
    pDVar2 = FUN_1000a39f();
    uVar3 = FUN_1000d4b4((int)param_1,pDVar2[0x14]);
    puVar7 = (undefined4 *)(uVar3 + 8);
    pcVar6 = (code *)*puVar7;
  }
  if (pcVar6 == (code *)0x1) {
    if (!bVar1) {
      return 0;
    }
    FUN_10009fde(1);
    return 0;
  }
  if (pcVar6 == (code *)0x0) {
    if (bVar1) {
      FUN_10009fde(1);
    }
                    /* WARNING: Subroutine does not return */
    __exit(3);
  }
  if (((param_1 == (DWORD *)&DAT_00000008) || (param_1 == (DWORD *)0xb)) ||
     (param_1 == (DWORD *)0x4)) {
    local_c = pDVar2[0x15];
    pDVar2[0x15] = 0;
    if (param_1 == (DWORD *)&DAT_00000008) {
      local_10 = pDVar2[0x16];
      pDVar2[0x16] = 0x8c;
      goto LAB_1000d42c;
    }
  }
  else {
LAB_1000d42c:
    if (param_1 == (DWORD *)&DAT_00000008) {
      if (DAT_10020fd8 < DAT_10020fdc + DAT_10020fd8) {
        iVar4 = DAT_10020fd8 * 0xc;
        iVar5 = DAT_10020fd8;
        do {
          iVar4 = iVar4 + 0xc;
          *(undefined4 *)((pDVar2[0x14] - 4) + iVar4) = 0;
          iVar5 = iVar5 + 1;
        } while (iVar5 < DAT_10020fdc + DAT_10020fd8);
      }
      goto LAB_1000d46a;
    }
  }
  *puVar7 = 0;
LAB_1000d46a:
  if (bVar1) {
    FUN_10009fde(1);
  }
  if (param_1 == (DWORD *)&DAT_00000008) {
    (*pcVar6)(8,pDVar2[0x16]);
  }
  else {
    (*pcVar6)(param_1);
    if ((param_1 != (DWORD *)0xb) && (param_1 != (DWORD *)0x4)) {
      return 0;
    }
  }
  pDVar2[0x15] = local_c;
  if (param_1 == (DWORD *)&DAT_00000008) {
    pDVar2[0x16] = local_10;
  }
  return 0;
}

