#include "BoardWidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QColor>
#include <QPen>
#include <QRandomGenerator>
#include <QInputDialog>
#include <QMessageBox>
#include <algorithm>
#include <QSet>
#include <QFile>
#include <QCoreApplication>
#include <QIODevice>
#include <QLineEdit>
#include <QPair>
#include <QStringList>

BoardWidget::BoardWidget(QWidget* parent) : QWidget(parent) {
    setMinimumSize(380, 360);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void BoardWidget::startNewGame(int rows, int cols, bool misere) {
    m_gameId = misere ? QStringLiteral("misere") : QStringLiteral("classic");
    m_rows = qMax(1, rows); m_cols = qMax(1, cols); m_misere = misere;
    m_cells.fill(QString(), m_rows*m_cols); m_numValues.fill(0, m_rows*m_cols);
    m_turn = QStringLiteral("X"); m_finished = false; m_moves = 0; m_selected = -1;
    m_xHistory.clear(); m_oHistory.clear(); m_sPoints = m_uPoints = m_lastSusCount = 0;
    m_status = QStringLiteral("X's turn"); m_humanInputEnabled = true;
    emit statusChanged(m_status); update();
}

void BoardWidget::startNewGame(const QString& id) {
    m_gameId = id;
    if (id == QStringLiteral("four")) { m_rows=6; m_cols=7; }
    else if (id == QStringLiteral("five")) { m_rows=5; m_cols=5; }
    else if (id == QStringLiteral("diamond")) { m_rows=5; m_cols=5; }
    else if (id == QStringLiteral("fourbyfour")) { m_rows=4; m_cols=4; }
    else if (id == QStringLiteral("pyramid")) { m_rows=3; m_cols=5; }
    else { m_rows=3; m_cols=3; }
    startNewGame(m_rows,m_cols,id==QStringLiteral("misere"));
    m_gameId=id;
    if (id==QStringLiteral("fourbyfour")) {
        const QString initial[16]={"O","X","O","X","","","","","","","","","X","O","X","O"};
        for(int i=0;i<16;++i)m_cells[i]=initial[i];
    }
    if (id==QStringLiteral("numerical")) m_status=QStringLiteral("X (odd numbers) starts");
    if (id==QStringLiteral("sus")) m_status=QStringLiteral("X plays S; O plays U");
    emit statusChanged(m_status); update();
}
void BoardWidget::setStatus(const QString& s){m_status=s;emit statusChanged(s);update();}
QString BoardWidget::currentTurn() const{return m_turn;}
bool BoardWidget::isFinished() const{return m_finished;}
void BoardWidget::setHumanInputEnabled(bool e){m_humanInputEnabled=e;}

bool BoardWidget::playable(int r,int c) const {
    if(r<0||r>=m_rows||c<0||c>=m_cols)return false;
    if(m_gameId==QStringLiteral("diamond")) return qAbs(r-2)+qAbs(c-2)<=2;
    if(m_gameId==QStringLiteral("pyramid")) return (r==0&&c==2)||(r==1&&c>=1&&c<=3)||(r==2);
    return true;
}
QRectF BoardWidget::cellRect(int r, int c) const
{
    // Keep every cell square, even on rectangular boards (Connect Four,
    // Pyramid, etc.). Fit the complete grid inside the widget and center it.
    const qreal availableWidth = qMax(1, width() - 30);
    const qreal availableHeight = qMax(1, height() - 30);
    const qreal cellSize = qMin(availableWidth / m_cols,
                               availableHeight / m_rows);
    const qreal boardWidth = cellSize * m_cols;
    const qreal boardHeight = cellSize * m_rows;
    const qreal x0 = (width() - boardWidth) / 2.0;
    const qreal y0 = (height() - boardHeight) / 2.0;

    return QRectF(x0 + c * cellSize + 3,
                  y0 + r * cellSize + 3,
                  cellSize - 6,
                  cellSize - 6);
}
void BoardWidget::paintEvent(QPaintEvent*) {
    QPainter p(this); p.setRenderHint(QPainter::Antialiasing);
    QFont f=p.font(); f.setBold(true); f.setPointSize(qMax(10, int(25.0/qMax(m_rows,m_cols)*3))); p.setFont(f);
    for(int r=0;r<m_rows;++r) for(int c=0;c<m_cols;++c) {
        if(!playable(r,c)) continue;
        QRectF b=cellRect(r,c); int i=r*m_cols+c;
        p.setPen(QPen(QColor("#34415F"),1.4)); p.setBrush(QColor("#1B2540")); p.drawRoundedRect(b,8,8);
        QString v=m_cells.value(i);
        if(m_gameId==QStringLiteral("memory")&&!v.isEmpty()) v=QStringLiteral("?");
        if(m_gameId==QStringLiteral("numerical")&&m_numValues.value(i)>0)v=QString::number(m_numValues[i]);
        if(!v.isEmpty()) { QColor color=(v=="X"||v=="S")?QColor("#FF6C9D"):QColor("#35E0D0"); p.setPen(color); p.drawText(b,Qt::AlignCenter,v); }
        if(m_gameId==QStringLiteral("fourbyfour")&&i==m_selected){p.setPen(QPen(QColor("#FFCA5C"),4));p.setBrush(Qt::NoBrush);p.drawRoundedRect(b.adjusted(3,3,-3,-3),8,8);}
    }
}

bool BoardWidget::checkLine(const QString& mark,int length) const {
    const int dirs[4][2]={{0,1},{1,0},{1,1},{1,-1}};
    for(int r=0;r<m_rows;++r)for(int c=0;c<m_cols;++c) if(m_cells[r*m_cols+c]==mark)
        for(auto& d:dirs){int n=0;for(int k=0;k<length;++k){int rr=r+k*d[0],cc=c+k*d[1];if(rr<0||rr>=m_rows||cc<0||cc>=m_cols||!playable(rr,cc)||m_cells[rr*m_cols+cc]!=mark)break;++n;}if(n==length)return true;}
    return false;
}
bool BoardWidget::boardFull() const {for(int r=0;r<m_rows;++r)for(int c=0;c<m_cols;++c)if(playable(r,c)&&m_cells[r*m_cols+c].isEmpty())return false;return true;}
int BoardWidget::countSequences(const QString& mark) const {int count=0;const int d[4][2]={{0,1},{1,0},{1,1},{1,-1}};for(int r=0;r<5;++r)for(int c=0;c<5;++c)for(auto&v:d){int er=r+2*v[0],ec=c+2*v[1];if(er>=0&&er<5&&ec>=0&&ec<5&&m_cells[r*5+c]==mark&&m_cells[(r+v[0])*5+c+v[1]]==mark&&m_cells[er*5+ec]==mark)++count;}return count;}
int BoardWidget::countSus() const {int n=0;const int d[4][2]={{0,1},{1,0},{1,1},{1,-1}};for(int r=0;r<3;++r)for(int c=0;c<3;++c)if(m_cells[r*3+c]=="S")for(auto&v:d){int r2=r+2*v[0],c2=c+2*v[1];if(r2>=0&&r2<3&&c2>=0&&c2<3&&m_cells[(r+v[0])*3+c+v[1]]=="U"&&m_cells[r2*3+c2]=="S")++n;}return n;}
void BoardWidget::finish(const QString& result){if(m_finished)return;m_finished=true;m_status=result;emit statusChanged(result);emit gameFinished(result);update();}

bool BoardWidget::makeMove(int r,int c,const QString& value) {
    if(m_finished||!playable(r,c))return false;int i=r*m_cols+c;
    if(m_gameId==QStringLiteral("four")) {if(c<0||c>=7)return false;r=5;while(r>=0&&!m_cells[r*7+c].isEmpty())--r;if(r<0)return false;i=r*7+c;}
    if(m_gameId==QStringLiteral("fourbyfour")) {
        if(m_selected<0){if(m_cells[i]!=m_turn)return false;m_selected=i;update();return true;}
        int sr=m_selected/m_cols,sc=m_selected%m_cols;if(!m_cells[i].isEmpty()||qAbs(sr-r)+qAbs(sc-c)!=1){m_selected=-1;update();return false;}
        m_cells[i]=m_turn;m_cells[m_selected].clear();m_selected=-1;++m_moves;
    } else {
        if(!m_cells[i].isEmpty())return false;
        if(m_gameId==QStringLiteral("word")){m_cells[i]=value;}
        else if(m_gameId==QStringLiteral("numerical")){bool ok=false;int n=value.toInt(&ok);if(!ok||n<1||n>9||n%2!=(m_turn=="X"?1:0))return false;for(int x:m_numValues)if(x==n)return false;m_numValues[i]=n;m_cells[i]=m_turn;}
        else if(m_gameId==QStringLiteral("sus")){m_cells[i]=(m_turn=="X"?"S":"U");}
        else m_cells[i]=m_turn;
        ++m_moves;
    }
    if(m_gameId==QStringLiteral("infinity")){QVector<int>& h=m_turn=="X"?m_xHistory:m_oHistory;if(h.size()>=3){m_cells[h.front()].clear();h.removeFirst();}h.push_back(i);}
    if(m_gameId==QStringLiteral("sus")){int now=countSus();int gained=now-m_lastSusCount;m_lastSusCount=now;if(gained>0){if(m_turn=="X")m_sPoints+=gained;else m_uPoints+=gained;}}
    afterMove();update();emit moveMade();return true;
}
void BoardWidget::afterMove(){
    const QString just=m_turn;
    if(m_gameId==QStringLiteral("misere")&&checkLine(just)){finish(just+QStringLiteral(" made three in a row and loses. ")+(just=="X"?"O wins!":"X wins!"));return;}
    if(m_gameId==QStringLiteral("word")){ // any three-letter line in dictionary
        static const QSet<QString> dict=[](){QSet<QString>s; QFile f(QCoreApplication::applicationDirPath()+"/dic.txt");if(!f.open(QIODevice::ReadOnly|QIODevice::Text)){f.setFileName(QCoreApplication::applicationDirPath()+"/original_games/Word Tic-tac-toe/dic.txt");f.open(QIODevice::ReadOnly|QIODevice::Text);}if(f.isOpen()){while(!f.atEnd())s.insert(QString::fromUtf8(f.readLine()).trimmed().toUpper());}return s;}();
        auto valid=[&](QString w){QString rev=w;std::reverse(rev.begin(),rev.end());return dict.contains(w)||dict.contains(rev);};
        for(int r=0;r<3;++r){QString a=m_cells[r*3]+m_cells[r*3+1]+m_cells[r*3+2],b=m_cells[r]+m_cells[3+r]+m_cells[6+r];if(valid(a)||valid(b)){finish(just+" formed a word and wins!");return;}}
        QString a=m_cells[0]+m_cells[4]+m_cells[8],b=m_cells[2]+m_cells[4]+m_cells[6];if(valid(a)||valid(b)){finish(just+" formed a word and wins!");return;}
    }
    if(m_gameId==QStringLiteral("diamond")){
        const int d[4][2]={{0,1},{1,0},{1,1},{1,-1}};
        for(int rr=0;rr<5;++rr)for(int cc=0;cc<5;++cc)if(m_cells[rr*5+cc]==just){
            int counts[4]={1,1,1,1};
            for(int k=0;k<4;++k){int dr=d[k][0],dc=d[k][1],r1=rr+dr,c1=cc+dc,r2=rr-dr,c2=cc-dc;while(r1>=0&&r1<5&&c1>=0&&c1<5&&m_cells[r1*5+c1]==just){++counts[k];r1+=dr;c1+=dc;}while(r2>=0&&r2<5&&c2>=0&&c2<5&&m_cells[r2*5+c2]==just){++counts[k];r2-=dr;c2-=dc;}}
            for(int a=0;a<4;++a)for(int b=0;b<4;++b)if(a!=b&&counts[a]>=3&&counts[b]>=4){finish(just+" wins with the diamond pattern!");return;}
        }
    } else if(m_gameId==QStringLiteral("four")&&checkLine(just,4)){finish(just+" connects four and wins!");return;}
    else if(m_gameId==QStringLiteral("fourbyfour")&&checkLine(just,3)){finish(just+" wins!");return;}
    else if(m_gameId==QStringLiteral("pyramid")&&checkLine(just,3)){finish(just+" wins!");return;}
    else if(m_gameId==QStringLiteral("memory")&&checkLine(just,3)){finish(just+" wins!");return;}
    else if(m_gameId==QStringLiteral("infinity")&&checkLine(just,3)){finish(just+" wins!");return;}
    else if(m_gameId==QStringLiteral("numerical")){auto line=[&](int a,int b,int c){return m_numValues[a]+m_numValues[b]+m_numValues[c]==15&&m_numValues[a]&&m_numValues[b]&&m_numValues[c];};for(int x=0;x<3;++x)if(line(x*3,x*3+1,x*3+2)||line(x,x+3,x+6)){finish(just+" wins with a sum of 15!");return;}if(line(0,4,8)||line(2,4,6)){finish(just+" wins with a sum of 15!");return;}}
    if(m_gameId==QStringLiteral("five")&&m_moves>=24){int x=countSequences("X"),o=countSequences("O");finish(x==o?"Draw!":(x>o?"X wins on sequence score!":"O wins on sequence score!"));return;}
    if(m_gameId==QStringLiteral("sus")&&m_moves>=9){finish(m_sPoints==m_uPoints?"Draw!":(m_sPoints>m_uPoints?"S player wins!":"U player wins!"));return;}
    if(m_gameId==QStringLiteral("fourbyfour")){bool any=false;for(int i=0;i<16;++i)if(m_cells[i]==m_turn){int rr=i/4,cc=i%4;int ds[4][2]={{1,0},{-1,0},{0,1},{0,-1}};for(auto&d:ds){int nr=rr+d[0],nc=cc+d[1];if(nr>=0&&nr<4&&nc>=0&&nc<4&&m_cells[nr*4+nc].isEmpty())any=true;}}if(!any){finish(just+" has no legal move. "+(just=="X"?"O wins!":"X wins!"));return;}}
    if(boardFull()){finish("It's a draw!");return;}
    m_turn=just=="X"?"O":"X";
    m_status=m_turn+QStringLiteral("'s turn");if(m_gameId=="numerical")m_status+=m_turn=="X"?" (odd number)":" (even number)";emit statusChanged(m_status);
}

int BoardWidget::chooseMove(bool smart) const {
    QVector<int> a;for(int r=0;r<m_rows;++r)for(int c=0;c<m_cols;++c)if(playable(r,c)&&m_cells[r*m_cols+c].isEmpty())a.push_back(r*m_cols+c);
    if(a.isEmpty())return -1;
    if(m_gameId=="four" ){QVector<int> cols;for(int c=0;c<7;++c)if(m_cells[c].isEmpty())cols.push_back(c);if(cols.isEmpty())return -1;return cols[QRandomGenerator::global()->bounded(cols.size())];}
    if(m_gameId=="fourbyfour"){QVector<int> moves;for(int i=0;i<16;++i)if(m_cells[i]==m_turn){int r=i/4,c=i%4;int ds[4][2]={{1,0},{-1,0},{0,1},{0,-1}};for(auto&d:ds){int rr=r+d[0],cc=c+d[1];if(rr>=0&&rr<4&&cc>=0&&cc<4&&m_cells[rr*4+cc].isEmpty())moves.push_back(rr*4+cc);}}if(moves.isEmpty())return -1;return moves[QRandomGenerator::global()->bounded(moves.size())];}
    if(smart&&m_rows==3&&m_cols==3){
        if(m_gameId=="misere"){
            for(int x:a){QVector<QString> copy=m_cells;copy[x]=m_turn;bool loses=false;for(int r=0;r<3;++r)if(copy[r*3]==m_turn&&copy[r*3+1]==m_turn&&copy[r*3+2]==m_turn)loses=true;for(int c=0;c<3;++c)if(copy[c]==m_turn&&copy[c+3]==m_turn&&copy[c+6]==m_turn)loses=true;if(copy[0]==m_turn&&copy[4]==m_turn&&copy[8]==m_turn)loses=true;if(copy[2]==m_turn&&copy[4]==m_turn&&copy[6]==m_turn)loses=true;if(!loses)return x;}
        } else {
            for(int x:a){QVector<QString> copy=m_cells;copy[x]=m_turn;for(int rr=0;rr<3;++rr)if(copy[rr*3]==m_turn&&copy[rr*3+1]==m_turn&&copy[rr*3+2]==m_turn)return x;for(int cc=0;cc<3;++cc)if(copy[cc]==m_turn&&copy[cc+3]==m_turn&&copy[cc+6]==m_turn)return x;if(copy[0]==m_turn&&copy[4]==m_turn&&copy[8]==m_turn)return x;if(copy[2]==m_turn&&copy[4]==m_turn&&copy[6]==m_turn)return x;}
        }
        const int pref[]={4,0,2,6,8,1,3,5,7};for(int x:pref)if(a.contains(x))return x;
    }
    return a[QRandomGenerator::global()->bounded(a.size())];
}
void BoardWidget::makeComputerMove(bool smart){if(m_finished)return;
    if(m_gameId=="fourbyfour"){
        QVector<QPair<int,int>> moves;
        for(int i=0;i<16;++i)if(m_cells[i]==m_turn){int r=i/4,c=i%4;const int d[4][2]={{1,0},{-1,0},{0,1},{0,-1}};for(auto&v:d){int rr=r+v[0],cc=c+v[1];if(rr>=0&&rr<4&&cc>=0&&cc<4&&m_cells[rr*4+cc].isEmpty())moves.push_back({i,rr*4+cc});}}
        if(moves.isEmpty()){finish(m_turn+" has no legal move.");return;}
        auto mv=moves[smart?QRandomGenerator::global()->bounded(moves.size()):QRandomGenerator::global()->bounded(moves.size())];m_selected=mv.first;makeMove(mv.second/4,mv.second%4);return;
    }
    int x=chooseMove(smart);if(x<0)return;int r=x/m_cols,c=x%m_cols;QString val;
    if(m_gameId=="word"){val=QString(QChar(ushort('A'+QRandomGenerator::global()->bounded(26))));}
    if(m_gameId=="numerical"){QVector<int> nums;for(int n=(m_turn=="X"?1:2);n<=9;n+=2){bool used=false;for(int v:m_numValues)if(v==n)used=true;if(!used)nums.push_back(n);}if(nums.isEmpty())return;val=QString::number(nums[QRandomGenerator::global()->bounded(nums.size())]);}
    makeMove(r,c,val);
}
void BoardWidget::mousePressEvent(QMouseEvent* e){if(m_finished||!m_humanInputEnabled||e->button()!=Qt::LeftButton)return;for(int r=0;r<m_rows;++r)for(int c=0;c<m_cols;++c)if(playable(r,c)&&cellRect(r,c).contains(e->position())){QString value;
    if(m_gameId=="word"){bool ok=false;value=QInputDialog::getText(this,"Choose a letter","Enter one letter:",QLineEdit::Normal,"A",&ok).trimmed().toUpper();if(!ok||value.size()!=1||!value[0].isLetter())return;}
    if(m_gameId=="numerical"){QStringList opts;for(int n=(m_turn=="X"?1:2);n<=9;n+=2){bool used=false;for(int v:m_numValues)if(v==n)used=true;if(!used)opts<<QString::number(n);}if(opts.isEmpty())return;bool ok=false;value=QInputDialog::getItem(this,"Choose number","Available numbers:",opts,0,false,&ok);if(!ok)return;}
    makeMove(r,c,value);return;}}
