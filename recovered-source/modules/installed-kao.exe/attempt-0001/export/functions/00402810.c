/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402810 thunk_FUN_0046d750
 * Signature and identifiers may be inferred. Body: 00402810-00402814
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0046d750(int param_1)

{
  float fVar1;
  float fVar2;
  int *piVar3;
  int iVar4;
  
  if (DAT_005660c0 == 0) {
    _DAT_00565eec = DAT_00578d24;
    fVar1 = 3.37e+38;
    _DAT_005669b0 = DAT_00578d24;
    _DAT_00565ef0 = DAT_00578d28;
    _DAT_00565ef4 = DAT_00578d2c;
    _DAT_005669b4 = DAT_00578d28;
    _DAT_005669b8 = DAT_00578d2c;
    if (0 < DAT_005a95a8) {
      piVar3 = &DAT_0057fe80;
      iVar4 = DAT_005a95a8;
      do {
        if ((((*piVar3 == 0xd) || (*piVar3 == 0x26)) &&
            (fVar2 = SQRT((DAT_00578d28 - (float)piVar3[-0x18]) *
                          (DAT_00578d28 - (float)piVar3[-0x18]) +
                          (DAT_00578d24 - (float)piVar3[-0x19]) *
                          (DAT_00578d24 - (float)piVar3[-0x19]) +
                          (DAT_00578d2c - (float)piVar3[-0x17]) *
                          (DAT_00578d2c - (float)piVar3[-0x17])), fVar2 < fVar1)) && (fVar2 < 300.0)
           ) {
          _DAT_005669b0 = (float)piVar3[-0x19];
          _DAT_005669b4 = (float)piVar3[-0x18];
          _DAT_005669b8 = (float)piVar3[-0x17];
          fVar1 = fVar2;
        }
        piVar3 = piVar3 + 0x23;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    DAT_005660c0 = 1;
    DAT_00566a2c = param_1 * 4;
    DAT_00565a7c = 0;
  }
  return;
}

