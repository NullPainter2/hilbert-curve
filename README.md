# Work in progress ...

I needed Hilbert curve, so I made this. https://en.wikipedia.org/wiki/Hilbert_curve

# Intended usage
```js
assert( textureW == 256 && textureH == 256 );
for( int y = 0; y< textureH; y++ )
{
  for( int x=0; x < textureW; x++ )
  {
    int offset = hilbert( x, y, 256 );
    DrawPixel( x, y, texture[ offset ] );
  }
}
```
# TODO
- [ ] non-rectangular input
- [ ] non-recursive solution

