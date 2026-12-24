# python3 src/build.py [grey]: inlines planck, core and the page into index.html
import sys, os
d = os.path.dirname(os.path.abspath(__file__)); r = lambda n: open(d + '/' + n).read()
t = r('grey.html' if 'grey' in sys.argv else 'page.html')
for k, f in (('/*PLANCK*/', 'planck.min.js'), ('/*CORE*/', 'core.js'), ('/*GAME*/', 'game.js')): t = t.replace(k, r(f).replace('</script', '<\\/script').split('//# sourceMappingURL')[0])
open(d + '/../index.html', 'w').write(t)
