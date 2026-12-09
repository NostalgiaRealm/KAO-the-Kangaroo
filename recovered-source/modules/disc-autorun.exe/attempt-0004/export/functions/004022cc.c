/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004022cc FUN_004022cc
 * Signature and identifiers may be inferred. Body: 004022cc-0040245d;00402465-0040246d
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_004022cc(int param_1)

{
  uint uVar1;
  char cVar2;
  uint *puVar3;
  undefined4 uVar4;
  uint uVar5;
  uint *puVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  
  DAT_0047d430 = 0;
  if ((DAT_0047d42c == '\0') && (cVar2 = FUN_00401a70(), cVar2 == '\0')) {
    DAT_0047d430 = 8;
    return 8;
  }
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (DAT_0047d045 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0047d434);
  }
  puVar6 = (uint *)(param_1 + -4);
  uVar5 = *puVar6;
  if ((uVar5 & 2) == 0) {
    DAT_0047d430 = 9;
    goto LAB_00402435;
  }
  _DAT_0047d420 = _DAT_0047d420 + -1;
  _DAT_0047d424 = _DAT_0047d424 - ((uVar5 & 0x7ffffffc) - 4);
  if ((uVar5 & 1) != 0) {
    uVar1 = *(uint *)(param_1 + -8);
    if (((int)uVar1 < 0xc) || ((uVar1 & 0x80000003) != 0)) {
      DAT_0047d430 = 10;
      goto LAB_00402435;
    }
    puVar6 = (uint *)((int)puVar6 - uVar1);
    if (uVar1 != puVar6[2]) {
      DAT_0047d430 = 10;
      goto LAB_00402435;
    }
    uVar5 = uVar5 + uVar1;
    FUN_00401c14((int *)puVar6);
  }
  uVar5 = uVar5 & 0x7ffffffc;
  puVar3 = (uint *)((int)puVar6 + uVar5);
  if (puVar3 == DAT_0047d488) {
    DAT_0047d488 = (uint *)((int)DAT_0047d488 - uVar5);
    DAT_0047d484 = DAT_0047d484 + uVar5;
    if (0x3c00 < DAT_0047d484) {
      FUN_00401eec();
    }
    FUN_0040363c();
    return 0;
  }
  if ((*puVar3 & 2) == 0) {
    if (((puVar3[1] == 0) || (*puVar3 == 0)) || ((int)puVar3[2] < 0xc)) {
      DAT_0047d430 = 0xb;
      goto LAB_00402435;
    }
    uVar5 = uVar5 + puVar3[2];
    FUN_00401c14((int *)puVar3);
  }
  else {
    if ((*puVar3 & 0x7ffffffc) < 4) {
      DAT_0047d430 = 0xb;
      goto LAB_00402435;
    }
    *puVar3 = *puVar3 | 1;
  }
  FUN_00401e64(puVar6,uVar5);
LAB_00402435:
  uVar4 = 0;
  *in_FS_OFFSET = uStack_20;
  if (DAT_0047d045 != '\0') {
    uStack_20 = 0x40245d;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0047d434);
  }
  return uVar4;
}

