/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00402050 FUN_00402050
 * Signature and identifiers may be inferred. Body: 00402050-00402143
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * FUN_00402050(uint param_1)

{
  uint *puVar1;
  uint *puVar2;
  undefined4 uVar3;
  uint uVar4;
  
  while ((puVar1 = DAT_0047d480, puVar2 = DAT_0047d478, (int)DAT_0047d478[2] < (int)param_1 &&
         (uVar4 = DAT_0047d480[2], puVar2 = DAT_0047d480, (int)uVar4 < (int)param_1))) {
    DAT_0047d480[2] = param_1;
    puVar2 = puVar1;
    do {
      puVar2 = (uint *)puVar2[1];
    } while ((int)puVar2[2] < (int)param_1);
    DAT_0047d480[2] = uVar4;
    puVar1 = puVar2;
    if ((puVar2 != DAT_0047d480) ||
       (((int)param_1 < 0x1001 &&
        (puVar2 = (uint *)FUN_00402024(param_1), puVar1 = DAT_0047d480, puVar2 != (uint *)0x0))))
    break;
    uVar3 = FUN_00401fc4(param_1);
    puVar2 = DAT_0047d488;
    if ((char)uVar3 == '\0') {
      return (uint *)0x0;
    }
    if ((int)param_1 <= DAT_0047d484) {
      DAT_0047d484 = DAT_0047d484 - param_1;
      if (DAT_0047d484 < 0xc) {
        param_1 = param_1 + DAT_0047d484;
        DAT_0047d484 = 0;
      }
      DAT_0047d488 = (uint *)((int)DAT_0047d488 + param_1);
      *puVar2 = param_1 | 2;
      _DAT_0047d420 = _DAT_0047d420 + 1;
      _DAT_0047d424 = _DAT_0047d424 + (param_1 - 4);
      return puVar2 + 1;
    }
  }
  DAT_0047d480 = puVar1;
  FUN_00401c14((int *)puVar2);
  uVar4 = puVar2[2];
  if ((int)(uVar4 - param_1) < 0xc) {
    if (puVar2 == DAT_0047d480) {
      DAT_0047d480 = (uint *)puVar2[1];
    }
    *(uint *)((int)puVar2 + uVar4) = *(uint *)((int)puVar2 + uVar4) & 0xfffffffe;
  }
  else {
    FUN_00401e64((uint *)((int)puVar2 + param_1),uVar4 - param_1);
    uVar4 = param_1;
  }
  *puVar2 = uVar4 | 2;
  _DAT_0047d420 = _DAT_0047d420 + 1;
  _DAT_0047d424 = _DAT_0047d424 + (uVar4 - 4);
  return puVar2 + 1;
}

