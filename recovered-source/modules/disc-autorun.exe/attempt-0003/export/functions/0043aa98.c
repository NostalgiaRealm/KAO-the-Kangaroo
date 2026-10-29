/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043aa98 reviewed_launcher_0043aa98
 * Signature and identifiers may be inferred. Body: 0043aa98-0043ab4a
 * Decompiler message: 
 */

void reviewed_launcher_0043aa98(int *param_1,char param_2)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_0043f0ac(DAT_0047d7c4,(int)piVar1);
  if ((int *)piVar1[0x16] != (int *)0x0) {
    FUN_0043cc98((int *)piVar1[0x16],(int)piVar1);
    piVar1[0x16] = 0;
  }
  while( true ) {
    iVar3 = FUN_0043c948((int)piVar1);
    if (iVar3 < 1) break;
    piVar2 = (int *)FUN_0043c958((int)piVar1,0);
    FUN_00402e44(piVar2);
  }
  if (piVar1[10] != 0) {
    FUN_0043aeb4(piVar1,0);
    DestroyMenu((HMENU)piVar1[10]);
  }
  FUN_00402e44((int *)piVar1[0x14]);
  FUN_0040c3b4(piVar1 + 0xe);
  FUN_0040c3b4(piVar1 + 0x1b);
  if (*(ushort *)(piVar1 + 0x11) != 0) {
    FUN_0040fd88(DAT_0047d7cc,(uint)*(ushort *)(piVar1 + 0x11),'\0');
  }
  if ((int *)piVar1[0x10] != (int *)0x0) {
    FUN_00402e44((int *)piVar1[0x10]);
  }
  FUN_00414320(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

