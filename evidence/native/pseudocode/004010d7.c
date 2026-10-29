// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004010d7

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0040c6a0(int param_1)

{
  int iVar1;
  undefined4 uStack_68;
  float fStack_64;
  undefined4 uStack_60;
  
  iVar1 = thunk_FUN_00407b50(param_1,0xc1800000);
  if ((((iVar1 != 0) &&
       ((((*(char *)(param_1 + 0x60) == '\x01' || (*(char *)(param_1 + 0x60) == '\x03')) &&
         (*(int *)(param_1 + 0x5c) == 0)) &&
        ((DAT_00566998 == 0 && (*(int *)(param_1 + 0x58) == 0)))))) &&
      (*(int *)(param_1 + 0x124) == 0)) &&
     ((*(int *)(param_1 + 0x118) != 0 && ((*(byte *)(param_1 + 0x140) & 1) != 0)))) {
    fStack_64 = DAT_00578d28 + _DAT_004c7114;
    uStack_68 = DAT_00578d24;
    uStack_60 = DAT_00578d2c;
    thunk_FUN_004764e0(8,&uStack_68,0,1);
    *(undefined4 *)(param_1 + 0x5c) = 200;
    *(int *)(param_1 + 0x58) = *(int *)(param_1 + 0x58) + 100;
    DAT_00566998 = 0x104;
    thunk_FUN_00463690(*(short *)(param_1 + 0x18) << 3,*(undefined4 *)(param_1 + 0x118),0);
    thunk_FUN_0040b1d0(0,s_Nin_PaIN5__d_004cd6b0,*(undefined4 *)(param_1 + 0x118));
  }
  return;
}


