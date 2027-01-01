#pragma once
// Draw only on the existing OLED. Honor motion-off, portrait and custom eyes.
void spark(int x, int y, int r) {
  oled.drawFastHLine(x-r, y, 2*r+1, 1);
  oled.drawFastVLine(x, y-r, 2*r+1, 1);
}
void confetti(int t) {
  for (int i = 0; i < 18; ++i) {
    int x = (i*41 + t/5) % oled.width();
    int y = (i*17 + t*(i%3+1)) % oled.height();
    if (i%3) oled.drawLine(x,y,x+1,y+2,1);
    else spark(x,y,1+(i+t/4)%2);
  }
}
void dancingNotes(int t) {
  int mid = oled.height()/2;
  for (int i : {-1,1}) {
    int x = oled.width()/2 + i*(oled.width()/2-8);
    int y = mid+22-(t+(i+1)*5)%13;
    oled.fillCircle(x,y,2,1);
    oled.drawFastVLine(x+2,y-7,8,1);
    oled.drawLine(x+2,y-7,x+5,y-5,1);
  }
}
void drawScene(Reaction r, uint32_t now) {
  using enum Reaction;
  int w = oled.width(), x = w/2, y = oled.height()/2;
  int t = !v[5] ? 0 : (r == Dance ? now/110 % 10000 : (now-brain.start)/100);
  shownMood = sceneFace(r, t);
  if (r == Birthday || r == Win) {
    confetti(t);
    oled.fillRoundRect(x-min(w/2,55), y-29, min(w,110), 12, 4, 1);
    oled.setTextColor(0);
    lineAt(r == Win ? "FOCUS WIN" : (w > 64 ? "HAPPY BIRTHDAY" : "BIRTHDAY!"), y-27);
    oled.setTextColor(1);
    if (r == Birthday) {
      oled.fillRoundRect(x-20,y+3,40,16,3,1);
      for (int j : {-11,0,11}) {
        oled.drawFastVLine(x+j,y-4,8,1);
        int flicker = (t/2+j+12)%3;
        oled.fillTriangle(x+j-2,y-7,x+j+2,y-7,x+j+flicker-1,y-12-flicker,1);
      }
      oled.fillCircle(x-8,y+9,2,0); oled.fillCircle(x+8,y+9,2,0);
      oled.drawLine(x-3,y+12,x,y+14,0); oled.drawLine(x,y+14,x+3,y+12,0);
      oled.drawFastHLine(x-24,y+20,48,1);
    } else {
      int lift = (t/2)%4;
      oled.fillRoundRect(x-12,y-9-lift,24,17,6,1);
      for(int side : {-1,1})oled.drawCircle(x+side*12,y-3-lift,6,1);
      oled.fillRect(x-2,y+7-lift,5,7,1);
      oled.fillRect(x-10,y+13-lift,21,3,1);
      oled.drawLine(x-5,y-2-lift,x-1,y+2-lift,0);
      oled.drawLine(x-1,y+2-lift,x+6,y-6-lift,0);
      lineAt("Break time", y+22);
    }
    return;
  }
  if (r == Dizzy) {
    for (int side : {-1,1}) {
      int center = x+side*w/4;
      int a = center, b = y-4;
      for (int j = 1; j <= 50; ++j) {
        float radius = j*(w>64 ? .31f : .2f), angle = j*.32f+t*.65f;
        int c = center+roundf(radius*cosf(angle)), d = y-4+roundf(radius*sinf(angle));
        oled.drawLine(a,b,c,d,1); a=c; b=d;
      }
    }
    lineAt("~ oops ~",y+18);
    return;
  }
  if (r == Play) {
    // A little solo game of paddle ball.
    int span = w-14, step = (t*6)%(2*span);
    int bx=7+min(step,2*span-step), by=y-13+abs((t*3)%52-26);
    oled.fillCircle(bx,by,3,1);
    for (int side : {-1,1}) {
      int py=side<0 ? by : y+((by-y)*2/3);
      oled.fillRoundRect(x+side*(x-4)-1,py-7,3,15,1,1);
    }
    lineAt("1P vs ME",y+23);
    return;
  }
  int f = sceneFace(r, t);
  int bounce = (r==Dance || r==Excited) ? (abs(t%8-4)-2)*2 : 0;
  face(f, now, bounce);
  if (r == Dance) dancingNotes(t);
  if (r == Hello || r == Excited) {
    for (int side : {-1,1}) spark(x+side*(x-6),y-17+(t%5),1+t%3);
  }
  if (r == Grumpy) {
    for (int i = 0; i<3; ++i) spark(x-6+i*6,y-21-((i+t)%6),1);
  }
  const char *caption = sceneCaption(r);
  if (caption) {
    oled.fillRect(0, y+21, w, 11, 0);
    lineAt(caption,y+23);
  }
}
