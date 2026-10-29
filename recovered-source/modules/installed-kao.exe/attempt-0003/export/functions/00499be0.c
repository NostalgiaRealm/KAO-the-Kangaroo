/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00499be0 FUN_00499be0
 * Signature and identifiers may be inferred. Body: 00499be0-00499d6e
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00499be0(uint param_1,int param_2)

{
  int iVar1;
  float *pfVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  int iVar6;
  int local_4;
  
  if (0 < param_2) {
    pbVar3 = (byte *)(param_1 + 0x34);
    local_4 = param_2;
    do {
      if (((((*(int *)(pbVar3 + 0x28) != 0) && ((*pbVar3 & 0x80) == 0)) &&
           (*(float *)(pbVar3 + -0x30) < _DAT_005cce04)) &&
          ((_DAT_005cce10 < *(float *)(pbVar3 + -0x24) &&
           (*(float *)(pbVar3 + -0x2c) < _DAT_005cce08)))) &&
         ((_DAT_005cce14 < *(float *)(pbVar3 + -0x20) &&
          ((*(float *)(pbVar3 + -0x28) < _DAT_005cce0c &&
           (_DAT_005cce18 < *(float *)(pbVar3 + -0x1c))))))) {
        pfVar2 = *(float **)(pbVar3 + 4);
        pbVar4 = *(byte **)(pbVar3 + 0xe8);
        param_1 = 0;
        if (*(int *)(pbVar3 + 0x10) != 0) {
          do {
            if ((pfVar2[1] - _DAT_005cce24) * (pfVar2[1] - _DAT_005cce24) +
                (*pfVar2 - _DAT_005cce20) * (*pfVar2 - _DAT_005cce20) +
                (pfVar2[2] - _DAT_005cce28) * (pfVar2[2] - _DAT_005cce28) <= _DAT_005cce30) {
              iVar6 = 0x10;
              pbVar5 = pbVar4;
              do {
                iVar1 = __ftol();
                iVar1 = iVar1 + (uint)*pbVar5;
                if (iVar1 < 0x100) {
                  *pbVar5 = (iVar1 < 0) - 1U & (byte)iVar1;
                }
                else {
                  *pbVar5 = 0xff;
                }
                iVar6 = iVar6 + 4;
                pbVar5 = pbVar5 + 1;
              } while (iVar6 < 0x1c);
            }
            pfVar2 = pfVar2 + 4;
            pbVar4 = pbVar4 + 4;
            param_1 = param_1 + 1;
          } while (param_1 < *(uint *)(pbVar3 + 0x10));
        }
      }
      pbVar3 = pbVar3 + 0x200;
      local_4 = local_4 + -1;
    } while (local_4 != 0);
  }
  return;
}

