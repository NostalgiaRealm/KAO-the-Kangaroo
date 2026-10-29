/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401262 thunk_FUN_00450a40
 * Signature and identifiers may be inferred. Body: 00401262-00401266
 * Decompiler message: 
 */

void thunk_FUN_00450a40(uint *param_1,uint param_2,int param_3)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  uint *puVar4;
  uint *puVar5;
  
  puVar2 = (uint *)thunk_FUN_0049a540(param_2 * 0x3c,0x300,
                                      s_C__Tate_Tatuator_denis_asrc_kf_c_004d4cd0);
  uVar3 = 0;
  puVar4 = puVar2;
  puVar5 = param_1;
  if (param_2 != 0) {
    do {
      puVar4[1] = *puVar5;
      puVar4[2] = puVar5[1];
      uVar1 = puVar5[2];
      *puVar4 = uVar3;
      uVar3 = uVar3 + 1;
      puVar4[3] = uVar1;
      puVar4 = puVar4 + 0xf;
      puVar5 = puVar5 + 9;
    } while (uVar3 < param_2);
  }
  uVar3 = param_2 + 1;
  if (param_3 == 0) {
    uVar3 = param_2;
  }
  thunk_FUN_0044ef30(puVar2,param_2,1,uVar3,param_3);
  if (param_2 != 0) {
    puVar4 = puVar2 + 4;
    puVar5 = param_1 + 3;
    do {
      puVar5[3] = puVar4[3];
      puVar5[4] = puVar4[4];
      puVar5[5] = puVar4[5];
      *puVar5 = *puVar4;
      param_2 = param_2 - 1;
      puVar5[1] = puVar4[1];
      puVar5[2] = puVar4[2];
      puVar4 = puVar4 + 0xf;
      puVar5 = puVar5 + 9;
    } while (param_2 != 0);
  }
  thunk_FUN_0049a740(puVar2,0x310,s_C__Tate_Tatuator_denis_asrc_kf_c_004d4cd0);
  return;
}

