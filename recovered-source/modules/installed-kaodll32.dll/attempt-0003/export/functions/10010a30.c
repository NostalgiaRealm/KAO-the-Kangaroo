/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10010a30 FUN_10010a30
 * Signature and identifiers may be inferred. Body: 10010a30-10010aaa
 * Decompiler message: 
 */

void __cdecl FUN_10010a30(int *param_1,uint param_2,int param_3)

{
  ushort *puVar1;
  uint uVar2;
  ushort *puVar3;
  uint uVar4;
  undefined *puVar5;
  ushort local_c;
  undefined4 uStack_a;
  undefined2 uStack_6;
  undefined4 local_4;
  
  puVar5 = &DAT_100176e8;
  if (param_2 != 0) {
    if ((int)param_2 < 0) {
      param_2 = -param_2;
      puVar5 = &DAT_10017848;
    }
    if (param_3 == 0) {
      *(undefined2 *)param_1 = 0;
    }
    while (param_2 != 0) {
      puVar5 = puVar5 + 0x54;
      uVar4 = (int)param_2 >> 3;
      uVar2 = param_2 & 7;
      param_2 = uVar4;
      if (uVar2 != 0) {
        puVar1 = (ushort *)(puVar5 + uVar2 * 0xc);
        puVar3 = puVar1;
        if (0x7fff < *puVar1) {
          puVar3 = &local_c;
          local_c = (ushort)*(undefined4 *)puVar1;
          uStack_a._0_2_ = (undefined2)((uint)*(undefined4 *)puVar1 >> 0x10);
          uStack_a._2_2_ = (undefined2)*(undefined4 *)(puVar1 + 2);
          uStack_6 = (undefined2)((uint)*(undefined4 *)(puVar1 + 2) >> 0x10);
          local_4 = *(undefined4 *)(puVar1 + 4);
          uStack_a = CONCAT22(uStack_a._2_2_,(undefined2)uStack_a) + -1;
        }
        FUN_10010780(param_1,(int *)puVar3);
      }
    }
  }
  return;
}

