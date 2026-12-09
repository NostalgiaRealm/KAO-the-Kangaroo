/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100075e0 gap_routine_100075e0
 * Signature and identifiers may be inferred. Body: 100075e0-10007622;10007624-10007629;1000762c-10007663
 * Decompiler message: 
 */

int gap_routine_100075e0(byte *param_1,byte *param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  byte bVar3;
  byte bVar4;
  bool bVar5;
  
  if (((uint)param_1 & 3) != 0) {
    if (((uint)param_1 & 1) != 0) {
      bVar4 = *param_1;
      param_1 = param_1 + 1;
      bVar5 = bVar4 < *param_2;
      if (bVar4 != *param_2) goto LAB_10007624;
      param_2 = param_2 + 1;
      if (bVar4 == 0) {
        return 0;
      }
      if (((uint)param_1 & 2) == 0) goto LAB_100075f0;
    }
    uVar1 = *(undefined2 *)param_1;
    param_1 = param_1 + 2;
    bVar4 = (byte)uVar1;
    bVar5 = bVar4 < *param_2;
    if (bVar4 != *param_2) goto LAB_10007624;
    if (bVar4 == 0) {
      return 0;
    }
    bVar4 = (byte)((ushort)uVar1 >> 8);
    bVar5 = bVar4 < param_2[1];
    if (bVar4 != param_2[1]) goto LAB_10007624;
    if (bVar4 == 0) {
      return 0;
    }
    param_2 = param_2 + 2;
  }
LAB_100075f0:
  while( true ) {
    uVar2 = *(undefined4 *)param_1;
    bVar4 = (byte)uVar2;
    bVar5 = bVar4 < *param_2;
    if (bVar4 != *param_2) break;
    if (bVar4 == 0) {
      return 0;
    }
    bVar4 = (byte)((uint)uVar2 >> 8);
    bVar5 = bVar4 < param_2[1];
    if (bVar4 != param_2[1]) break;
    if (bVar4 == 0) {
      return 0;
    }
    bVar4 = (byte)((uint)uVar2 >> 0x10);
    bVar5 = bVar4 < param_2[2];
    if (bVar4 != param_2[2]) break;
    bVar3 = (byte)((uint)uVar2 >> 0x18);
    if (bVar4 == 0) {
      return 0;
    }
    bVar5 = bVar3 < param_2[3];
    if (bVar3 != param_2[3]) break;
    param_2 = param_2 + 4;
    param_1 = param_1 + 4;
    if (bVar3 == 0) {
      return 0;
    }
  }
LAB_10007624:
  return (uint)bVar5 * -2 + 1;
}

