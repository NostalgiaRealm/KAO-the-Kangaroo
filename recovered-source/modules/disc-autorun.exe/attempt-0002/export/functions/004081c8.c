/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004081c8 FUN_004081c8
 * Signature and identifiers may be inferred. Body: 004081c8-00408293
 * Decompiler message: 
 */

void FUN_004081c8(byte *param_1,int *param_2)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  
  iVar2 = FUN_00403d68((int)param_1);
  pbVar5 = param_1 + iVar2;
  iVar2 = 0;
  for (pbVar3 = param_1; pbVar3 < pbVar5; pbVar3 = pbVar3 + 1) {
    bVar1 = *pbVar3;
    if (bVar1 == 10) {
      iVar2 = iVar2 + 1;
    }
    else if (bVar1 == 0xd) {
      if (pbVar3[1] == 10) {
        pbVar3 = pbVar3 + 1;
      }
      else {
        iVar2 = iVar2 + 1;
      }
    }
    else if (((byte)(&DAT_0047b10c)[(int)(uint)bVar1 >> 3] >> (bVar1 & 7) & 1) != 0) {
      pbVar3 = pbVar3 + 1;
    }
  }
  if (iVar2 == 0) {
    FUN_00403b3c(param_2,(undefined4 *)param_1);
  }
  else {
    FUN_00403bd0(param_2,(undefined4 *)0x0,(uint)(pbVar5 + (iVar2 - (int)param_1)));
    pbVar3 = (byte *)*param_2;
    while (pbVar4 = param_1, pbVar4 < pbVar5) {
      bVar1 = *pbVar4;
      if (bVar1 == 10) {
        *pbVar3 = 0xd;
        pbVar3[1] = 10;
        pbVar3 = pbVar3 + 2;
        param_1 = pbVar4 + 1;
      }
      else if (bVar1 == 0xd) {
        *pbVar3 = 0xd;
        pbVar3[1] = 10;
        pbVar3 = pbVar3 + 2;
        param_1 = pbVar4 + 1;
        if (pbVar4[1] == 10) {
          param_1 = pbVar4 + 2;
        }
      }
      else {
        if (((byte)(&DAT_0047b10c)[(int)(uint)bVar1 >> 3] >> (bVar1 & 7) & 1) != 0) {
          *pbVar3 = bVar1;
          pbVar3 = pbVar3 + 1;
          pbVar4 = pbVar4 + 1;
        }
        *pbVar3 = *pbVar4;
        pbVar3 = pbVar3 + 1;
        param_1 = pbVar4 + 1;
      }
    }
  }
  return;
}

