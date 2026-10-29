/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00402144 FUN_00402144
 * Signature and identifiers may be inferred. Body: 00402144-004022b7;004022bf-004022c8
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * FUN_00402144(int param_1)

{
  uint *puVar1;
  char cVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  
  if ((DAT_0047d42c == '\0') && (cVar2 = FUN_00401a70(), cVar2 == '\0')) {
    return (uint *)0x0;
  }
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (DAT_0047d045 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0047d434);
  }
  puVar4 = DAT_0047d488;
  uVar5 = param_1 + 7U & 0xfffffffc;
  if ((int)uVar5 < 0xc) {
    uVar5 = 0xc;
  }
  if ((int)uVar5 < 0x1001) {
    uVar3 = uVar5;
    if ((int)uVar5 < 0) {
      uVar3 = uVar5 + 3;
    }
    puVar1 = *(uint **)(DAT_0047d48c + -0xc + ((int)uVar3 >> 2) * 4);
    if (puVar1 != (uint *)0x0) {
      *(uint *)((int)puVar1 + uVar5) = *(uint *)((int)puVar1 + uVar5) & 0xfffffffe;
      puVar4 = (uint *)puVar1[1];
      if (puVar1 == puVar4) {
        uVar3 = uVar5;
        if ((int)uVar5 < 0) {
          uVar3 = uVar5 + 3;
        }
        *(undefined4 *)(DAT_0047d48c + -0xc + ((int)uVar3 >> 2) * 4) = 0;
      }
      else {
        uVar3 = uVar5;
        if ((int)uVar5 < 0) {
          uVar3 = uVar5 + 3;
        }
        *(uint **)(DAT_0047d48c + -0xc + ((int)uVar3 >> 2) * 4) = puVar4;
        uVar3 = *puVar1;
        *(uint **)(uVar3 + 4) = puVar4;
        *puVar4 = uVar3;
      }
      *puVar1 = puVar1[2] | 2;
      _DAT_0047d420 = _DAT_0047d420 + 1;
      _DAT_0047d424 = _DAT_0047d424 + (uVar5 - 4);
      FUN_0040363c();
      return puVar1 + 1;
    }
  }
  if ((int)uVar5 <= DAT_0047d484) {
    DAT_0047d484 = DAT_0047d484 - uVar5;
    if (DAT_0047d484 < 0xc) {
      uVar5 = uVar5 + DAT_0047d484;
      DAT_0047d484 = 0;
    }
    DAT_0047d488 = (uint *)((int)DAT_0047d488 + uVar5);
    *puVar4 = uVar5 | 2;
    _DAT_0047d420 = _DAT_0047d420 + 1;
    _DAT_0047d424 = _DAT_0047d424 + (uVar5 - 4);
    FUN_0040363c();
    return puVar4 + 1;
  }
  FUN_00402050(uVar5);
  puVar4 = (uint *)0x0;
  *in_FS_OFFSET = uStack_24;
  if (DAT_0047d045 != '\0') {
    uStack_24 = 0x4022b7;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0047d434);
  }
  return puVar4;
}

