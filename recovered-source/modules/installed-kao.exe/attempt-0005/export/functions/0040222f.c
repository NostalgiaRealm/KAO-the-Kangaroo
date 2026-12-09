/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040222f thunk_FUN_004068b0
 * Signature and identifiers may be inferred. Body: 0040222f-00402233
 * Decompiler message: 
 */

undefined4 thunk_FUN_004068b0(int param_1,undefined2 *param_2,undefined2 *param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = param_4;
  if (((DAT_005ccf78 != 0) && (DAT_004e4c9c == 0)) && (param_3 != (undefined2 *)0x0)) {
    param_4 = (int)param_3;
    iVar5 = iVar1 * 0x14;
    param_3 = param_2;
    do {
      uVar2 = *(uint *)(&DAT_0050bda8 + iVar5);
      if ((uVar2 & 1) == 0) {
        uVar2 = *(byte *)((uVar2 >> 1) + param_1) & 0xf;
      }
      else {
        uVar2 = (uint)(*(byte *)((uVar2 >> 1) + param_1) >> 4);
      }
      iVar4 = 0;
      if ((uVar2 & 4) != 0) {
        iVar4 = *(int *)(&DAT_004cd3d0 + (&DAT_0050bda0)[iVar1 * 5] * 4);
      }
      if ((uVar2 & 2) != 0) {
        iVar4 = iVar4 + (*(int *)(&DAT_004cd3d0 + (&DAT_0050bda0)[iVar1 * 5] * 4) >> 1);
      }
      if ((uVar2 & 1) != 0) {
        iVar4 = iVar4 + (*(int *)(&DAT_004cd3d0 + (&DAT_0050bda0)[iVar1 * 5] * 4) >> 2);
      }
      iVar4 = iVar4 + (*(int *)(&DAT_004cd3d0 + (&DAT_0050bda0)[iVar1 * 5] * 4) >> 3);
      if ((uVar2 & 8) != 0) {
        iVar4 = -iVar4;
      }
      iVar3 = *(int *)(&DAT_004cd390 + uVar2 * 4) + (&DAT_0050bda0)[iVar1 * 5];
      (&DAT_0050bda0)[iVar1 * 5] = iVar3;
      if (iVar3 < 0) {
        (&DAT_0050bda0)[iVar1 * 5] = 0;
      }
      if (0x58 < (int)(&DAT_0050bda0)[iVar1 * 5]) {
        (&DAT_0050bda0)[iVar1 * 5] = 0x58;
      }
      iVar4 = (&DAT_0050bda4)[iVar1 * 5] + iVar4;
      (&DAT_0050bda4)[iVar1 * 5] = iVar4;
      if (iVar4 < 0x8000) {
        if (iVar4 < -0x8000) {
          (&DAT_0050bda4)[iVar1 * 5] = 0xffff8000;
        }
      }
      else {
        (&DAT_0050bda4)[iVar1 * 5] = 0x7fff;
      }
      *param_3 = *(undefined2 *)(&DAT_0050bda4 + iVar1 * 5);
      iVar4 = *(int *)(&DAT_0050bda8 + iVar5);
      *(int *)(&DAT_0050bda8 + iVar5) = iVar4 + 1;
      if (iVar4 + 1 == *(int *)(&DAT_0050bdac + iVar5)) {
        (&DAT_0050bda0)[iVar1 * 5] = 0;
        (&DAT_0050bda4)[iVar1 * 5] = 0;
        *(undefined4 *)(&DAT_0050bda8 + iVar5) = 0;
        if ((*(int *)(&DAT_0050bdb0 + iVar5) == 0) && (DAT_005ccf78 != 0)) {
          DAT_004e4c98 = 0;
          (**(code **)(*DAT_0050bdc8 + 0x48))(DAT_0050bdc8);
          (**(code **)(*DAT_0050bdc8 + 0x34))(DAT_0050bdc8,0);
          if (DAT_005ccf7c == 2) {
            (**(code **)(*DAT_004e4c94 + 0x48))(DAT_004e4c94);
            (**(code **)(*DAT_004e4c94 + 0x34))(DAT_004e4c94,0);
          }
        }
      }
      param_3 = param_3 + 1;
      param_4 = param_4 + -1;
    } while (param_4 != 0);
  }
  return 1;
}

