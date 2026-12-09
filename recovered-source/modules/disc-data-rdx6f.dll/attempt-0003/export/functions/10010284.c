/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10010284 FUN_10010284
 * Signature and identifiers may be inferred. Body: 10010284-10010309
 * Decompiler message: 
 */

uint FUN_10010284(char *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  void *this;
  byte local_7c [120];
  
  iVar1 = FUN_10010527(param_1);
  iVar2 = (*DAT_100dede4)(iVar1,(-(uint)(DAT_100dedc8 != 0) & 0xfffff005) + 0x1002,local_7c,0x78);
  if (iVar2 == 0) {
    DAT_100deddc = 0;
    uVar3 = 1;
  }
  else {
    uVar3 = FUN_100119e0(this,DAT_100dedd8,local_7c);
    if (uVar3 == 0) {
      iVar2 = FUN_1001038a((short)iVar1);
      if (iVar2 != 0) {
        DAT_100deddc = DAT_100deddc | 4;
        DAT_100dedc4 = iVar1;
        DAT_100dede0 = iVar1;
      }
    }
    uVar3 = ~DAT_100deddc >> 2 & 1;
  }
  return uVar3;
}

