
------------------roller coaster problem -------------------


const int K = ....; 
const int N = ....; 
mbx putnici[N]; 
//svaki putnik ima svoje sanduce 
mbx car;
mbx gotin;  
int vozese[K]; 


void car(){
    message message; 
    bool status; 
    while(true)
    {

       
        for(int i = 0; i < k;i++)
        {
            mbx_get(message, car, INF, status); 
            vozese[i] = message.id; 
            
        }

        //pusti ih sve odjednom da sednu 
        for(int i = 0; i < k; i++){
            mbx_put(message, putnici[vozese[i]]); 
        }

        for(int i = 0; i < k; i++)
        {
           
            mbx_get(message, gotin, INF, status); 
        }

        //svi su se ukrcali 

        drive(); 
        //sad je prazno sanduce tog putnika i mogu u isto sanduce da mu posaljem poruku da izadje 


        for(int i = 0; i < k; i++)
        {
            mbx_put(message, putnik[vozese[i]]); 
        }

        for(int i = 0; i < k; i++)
        {
            mbx_get(message, gotin, INF, status); 
        }
    }
}

void putnik(int id)
{
    message message; 
    bool status; 
    while(true)
    {
        setaj(); 

        message.id = id; 
        mbx_put(message, car); 

        //cekaj da me pusti u car
        mbx_get(message, putnik[id], INF, status); 


        riding(); 


        //smem da izadjem gotova voznja
        mbx_get(message, putnik[id], INF, status); 

        //izasao sam 
        message.id = id; 
        mbx_put(message, gotin); 




    }
}


-------------------------------proces sme da cita iz samo jednog sanduceta ----------------



const int K = ....; 
const int N = ....; 
mbx putnici[N]; 
//svaki putnik ima svoje sanduce 
mbx car;

int vozese[K]; 

queue<message> q; 


void car(){
    message message; 
    bool status; 
    while(true)
    {

        for(int i = 0; i < k;i++)
        {
            if (q.empty() == false)
            {
                message = q.pop(); 
            }
            else{
                mbx_get(message, car, INF, status); 
                
            }

            vozese[i] = message.id; 
            
            
        }

        //pusti ih sve odjednom da sednu 
        for(int i = 0; i < k; i++){
            msg_put(message, putnici[vozese[i]]); 
        }

        //svi su se ukrcali 

        drive(); 
        //sad je prazno sanduce tog putnika i mogu u isto sanduce da mu posaljem poruku da izadje 


        for(int i = 0; i < k; i++)
        {
            mbx_put(message, putnik[vozese[i]]); 
        }

        for(int i = 0; i < k;)
        {

            mbx_get(message, gotin, INF, status); 
            if(message.operation = "end"){
                i++; 
                //ok
            }
            else{
                q.add(message);  
            }
        }
    }
}

void putnik(int id)
{
    message message; 
    bool status; 
    while(true)
    {
        setaj(); 

        message.id = id; 
        message.operation = "start"; 
        mbx_put(message, car); 

        //cekaj da me pusti u car
        mbx_get(message, putnik[id], INF, status); 




        riding(); 


        //smem da izadjem gotova voznja
        mbx_get(message, putnik[id], INF, status); 

        //izasao sam 
        message.id = id; 
        message.operation = "end"; 
        mbx_put(message, car); 

    }
}









-------------------reades writers problem -------------------
samo jedan proces sme iz jednog sanduceta da cita


mbx start, end; 
void coordinator(){
    int w = 0; 
    int r = 0; 
    message messaage, n; 
    bool status; 

    while(true)
    {
        mbx_get(message, start, INF, status); 

        //preuzeo status

        if(message.operation == "startRead")
        {
            if(w > 0)
            {
                mbx_get(n, end, INF, status); 
                w--; 
            }
            r++; 
            mbx_put(message, readers[message.id]); 
        }
        else if(message.operation == "startWrite"){
            if(w > 0)
            {
                mbx_get(n, end, INF, status); 
                w--; 

            }
            
            while(r > 0)
            {
                mbx_get(n, end, INF, status); 
                r--; 
            }
            w++; 
            mbx_put(message, writers[message.id]); 

        }
        
    }

}

mbx readers[R]; 
void reader(int id){
    message message; 
    bool status; 

    while(true)
    {
        message.id = id; 
        message.operation = "startRead"; 
        mbx_put(message, start); 
        mbx_get(message, readers[id], INF, status); 
        read(); 

        mbx_put(message, end); 
    }
}

mbx writers[W]; 

void writer(int id)
{
    message message; 
    bool status; 

    while(true)
    {
        message.id = id; 
        message.operation = "startWrite"; 
        mbx_put(message, start); 
        mbx_get(message, writers[id], INF, status); 
        write(); 

        mbx_put(message, end); 
    }
}

--------------------readers writers ali tako da svaki proces moze da cita iz maks jednog sanduceta ------------------------
-----------znaci nema onog start i end, nego mora sve u jednom sanducetu ---------------
//moje resenje, poslala sam doliijanu da proveri da li je ok 


mbx box; 
queue<message> q; 
void coordinator(){
    int r = 0; 
    int w = 0; 
    message message, n; 
    bool status; 


    while(true)
    {

        if(q.empty() == false){
            message = q.pop(); 
        }
        else mbx_get(message, box, INF, status); 

        if(message.operation == "startRead")
        {

            while(w > 0)
            {
               
                    mbx_get(n, box, INF, status); 
                    if(n.operation == "endWrite")
                    {
                        w--;     
                    }
                    else{
                        //u queue stavljamo samo one procese koji traze da zapocnu nema potreba da ne odradimo end operacije 
                        q.insert(n); 
                    }
                
            }
            r++; 
            mbx_put(message, readers[message.id]); 
        }
        else if(message.operation == "startWrite"){

            while(w > 0){

                mbx_get(n, box, INF, status); 
                if(n.operation == "endWrite")
                {
                    w--; 
                    
                    
                }
                else{
                    //u queue stavljamo samo one procese koji traze da zapocnu nema potreba da ne odradimo end operacije 
                    q.insert(n); 
                }
            }
            
            while(r > 0)
            {
                mbx_get(n, box, INF, status); 
                if(n.operation == "endRead")
                {
                    r--; 
                }
                else{
                    //u queue stavljamo samo one procese koji traze da zapocnu nema potreba da ne odradimo end operacije 
                    q.insert(n); 
                }
            }
            w++; 
            mbx_put(message, readers[message.id]); 
        }
        else if(message.operation == "endRead")
        {
            r--; 
        }
        else{
            w--; 
        }
    }
}

mbx readers[R];
void reader(int id)
{
    message message, 
    bool status; 

    while(true)
    {
        message.id = id; 
        message.operation = "startRead"; 
        mbx_put(message, box); 
        mbx_get(message, readers[id], INF, status); 

        read(); 


        message.operation = "endRead"; 
        mbx_put(message, box); 
    }
}


mbx writers[R];
void writer(int id)
{
    message message, 
    bool status; 

    while(true)
    {
        message.id = id; 
        message.operation = "startWrite"; 
        mbx_put(message, box); 
        mbx_get(message, writers[id], INF, status); 

        write(); 

 
        message.operation = "endWrite"; 
        mbx_put(message, box); 
    }
}


-----------------------kao njihovo resenje da probam------------------------


mbx box; 


queue<message> q; 
void coordinator(){
    int r = 0; 
    int w = 0; 
    message message, n; 
    bool status; 


    while(true)
    {

        //odavde mi treba samo da uzmem ako mogu da oslobodim jer inace mu menjam redosled i ne mogu da dodju nove end operacije
        if(q.empty() == false && (q.peek().operation = "startRead" && w == 0) || (q.peek().operation == "startwrite" && r == 0 && w == 0)) 
        {
            message = q.pop(); 
        }
        else {
         msg_get(message, box, INF, status); 
         //ne moze da se odradjuje ovaj zahtev ako neko ceka u redu, jer bi ga preredio, moze samo ako je neka end operacija ali start ne 
         if(q.empty() == false && (message.operation == "startRead" || message.operation == "startWrite"))
         {
            q.insert(message); 
         }

        }

        switch(message.operation)
        {
            case "startRead": 
            if(w > 0)
            {
                q.insert(message); 

            }
            else{
                r++; 
                mbx_put(message, readers[message.id]); 
            }
            break; 

            case "startWrite": 


            if( w > 0 || r > 0)
            {
                q.insert(message); 
            }
            else{
                w++; 
                mbx_put(message, writers[message.id]); 
            }

            break; 

            
            case "endRead": 
            r--; 
            break; 

            case "endWrite": 

            w--; 
            break; 
        }
    }
}

mbx readers[R];
void reader(int id)
{
    message message, 
    bool status; 

    while(true)
    {
        message.id = id; 
        message.operation = "startRead"; 
        mbx_put(message, box); 
        mbx_get(message, readers[id], INF, status); 

        read(); 


        message.operation = "endRead"; 
        mbx_put(message, box); 
    }
}


mbx writers[R];
void writer(int id)
{
    message message, 
    bool status; 

    while(true)
    {
        message.id = id; 
        message.operation = "startWrite"; 
        mbx_put(message, box); 
        mbx_get(message, writers[id], INF, status); 

        write(); 

 
        message.operation = "endWrite"; 
        mbx_put(message, box); 
    }
}


--------------------broadcast-----------

mbx cvor[N]; 
void Initiator(){
    int pocetnicvor = ...; 
    message message; 
    mbx_put(message, cvor[pocetnicvor]); 

}


void cvor(int id){
    message message; 
    bool status;

    int susedi[] = ...; //nekako se inicijalizuju


    while(true)
    {
        mbx_get(message, cvor[id], INF, status); 
        //primio poruku sad je salje svojim susedima 

        for(int i = 0; i > susedi.size(); i++)
        {
            mbx_put(message, cvor[susedi[i]]); 
        }
        //a onda pokupi poruke iz sanduceta od ostalih svojih susseda 

        for(int i = 0; i < susedi.size() -1 ; i++)
        {
            mbx_get(message, cvor[id], INF, status); 
        }
    }
}


----------------------dining philoosphers-------------

mbx forks[N]; 
mbx phil[N]; 

// void fork(int id)
// {
//     message message; 
//     bool status; 
//     bool free = true; 

//     queue<message> q; 

//     while(true)
//     {
//         if(q.empty() == false && free)
//         {
//             message = q.pop(); 
//         }
//         else mbx_get(messsage, forks[id], INF, status); 

//         if(message.operation == "start" && free)
//         {
//             free = false; 
//             mbx_put(message, phil[message.id]); 
//         }
//         else if(message.operation == "end")
//         {
//             free = true; 
//         }
//         else {
//             //mora da ceka na viljusku
//             q.insert(message); 
//         } 
//     }
// }

//moze ovo za fork ali mogu da iskoristim info da pored mene samo jos jedan filozof moze traziti istu viljusku kao ja pa nema potrebe da imam queue


void fork(int id)
{
    message message, n; 
    bool status; 

    bool free = true;

    while(true)
    {
        
        if(wantToEat == null)
        {mbx_get(messsage, forks[id], INF, status); }
        else {
            message = wantToEat; 
            wantToEat = null; 
        }
        mbx_put(message, phil[message.id]);

        mbx_get(message , forks[id], INF, status); 

        if(message.operation == "start" )
        {
            wantToEat = message; 
            mbx_get(message , forks[id], INF, status);//sigurno end 
             
        }
        
    
    }
}


void philosopher(int id)
{
    message message, n; 
    bool status; 
    int left = id; 
    int right = (id + 1) mod N; 
    if(i == N - 1)
    {
        left = 0;
        right = id; 
    }
    while(true)
    {
        think(); 
    
        message.id = id; 
        message.operation = "start"; 
        mbx_put(message, forks[left]); 
    
        mbx_get(n, phil[id], INF, status); 
        mbx_put(message, forks[right]); 
        mbx_get(n, phil[id], INF, status); 

        eat(); 

        
        message.id = id; 
        message.operation = "end"; 
        mbx_put(message, forks[left]); 
        mbx_put(message, forks[right]); 
    }
}









---------------------------------------------------

-----------------------------csp-----------------------


[X::X || west::West || east::East]


X::*[
    char c; 
    west?c -> [
        
        c != '*' -> east!c; 
        []
        c == '*' -> [
            west?c -> [

                c == "*" -> east!'^'; 
                []
                c != '*' -> [east!'*'; east!c; ]
            ]

        ]
    
    ]; 

]




--------------------binarni semafor-------------


[Semaphore::SEM || (i: 1..N)P(i)::Proc]

SEM::[
    int val;
    val = ...;  

    *[
        val > 0 , (i: 1..N)P(i)?wait() -> val = val - 1; 
        []
        (i: 1..N)P(i)?signal() -> val++; 
    ]

]



---------------PRODUCER CONSUMER-----------------


[(i: 1..N)Producer(i)::Producer || (i : 1..M)Consumer(i)::Consumer || Buffer::Buffer]


Buffer::[

    int B; 
    B = ...; 
    int buffer(0..B - 1); 
    int tail = 0; 
    int head = 0; 
    int size = 0; 

    *[

        size < B, (i: 1..N)Producer(i)?put(item) -> [
            buffer[tail] = item; 
            tail = (tail + 1)mod B; 
            size = size + 1; 
        ]
        []
        size > 0, (i : 1..M)Consumer(i)?get() -> [

            int item; 
            item = buffer[head]; 
            head = (head + 1) mod B; 
            size = size - 1; 
            Consumer(i)?item;  
        ]
    ]

]

Producer::*[

    int item; 
    item = produce(); 
    buffer!put(item); 

]

Consumer::*[

    int item; 
    buffer!get(); 
    buffer?item; 
    consume();
]


------------------faktorijel------------------


[(i: 1..LIMIT)fact(i)::fact(i) || User::USER]

USER::[

    int n; 
    n = ...; 
    int result;
    true -> [
        fact(1)!N; 
        fact(1)?result; 
    ]
]


fact(i)::*[
 
    int n; 
    int number; 
    fact(i - 1)?n -> [
        n > 0 -> [
            fact(i + 1)!(n - 1); 
            fact(i + 1)?number; 
            fact(i - 1)!(n * number); ]
        []
        n = 0 -> fact(i - 1)!1; 
    ]

    []

    
    
    
]



-------------------skup----------------------------


[X::X, Skup::Skup]


Skup::[

    int size = 0; 
    int j; 
    int content(0..99); 
    int i; 
    

    *[
        X?insert(n) -> [//dva scenarija ili ima mesta ili nema mesta 
            SEARCH; 
            i < size -> skip
            []
            i == size and  size < 100 -> [content[size] = n; size = size + 1; ]
            
        ]
        []
        X?has(n) -> [
            SEARCH; 
            i < size -> X!"ima"; 
            []
            i == size -> X!"nema"; 
        ]
        []
        X?scan() -> [
            j = 0; 
            *[
                j < size -> [X!next(content[j]); j = J = 1; ]
            ]
            X!noneleft(); 
        ]
    ]
]


SEARCH::[

    int i; 
    i = 0; 
        *[
            i < size and content[i] != n -> i = i + 1; 
        ]
]


-----------------SKUP VERZIJA 2-------------------






------------------mnozenje matrice-----------------



[(i: 1..3)WEST(i, 0)::west(i, 0) || (i: 1..3)EAST(i, 4)::east(i, 4) || (j: 1..3)NORTH(0, j)::north(0..j) || (j: 1..3)SOUTH(4, j)::south(4, j) || (i: 1..3)(j: 1..3)A(i, j)::element(i, j)]


//salje element za mnozenje prvom elementu te vrste 
west(i, j)::[

    int el; 

   *[
        true -> [ el =...; A(j + 1, i)!el; ]
   ]

]
//dobija nesto nebitno
east(i, j)::[

    int el; 

    *[
        A(i, j - 1)?el -> skip; 
    ]

]

north(i, j)::*[

    true -> [
        A(i + 1, j)!0; 
    ]

]

//dobija resenje
south(i, j)::[

    int el; 
    *[
        A(i - 1, j)?el -> skip; //ne znam sta radi sa tim elementom, stavila skip
    ]
    
]


element(i, j)::[
    int val; 
    val = ...;
    int sabiranje; 
    int mnozenje; 
    *[
        A(i , j - 1)?mnozenje -> [
            A(i - 1, j)?sabiranje -> [

                A(i + 1, j)!(val * mnozenje + sabiranje); 
                A(i, j + 1)!(mnozenje); 
            ]
        ]
    ]
]



------------------------dining philosophers-----------

[(i: 0..N - 1)Philosopher(i)::philosopher(i) || Room::Room || (i: 0..N - 1)Forks(i)::Forks(i)]


Philosopher(i)::[
    int left = i; 
    int right = (i + 1) mod N; 
    


    *[
        true -> [
            THINK; 
            Room!ticket(); 
            Forks(left)!take(); 
            Forks(right)!take(); 
        

            EAT; 

            Forks(left)!free(); 
            Forks(right)!free(); 
            Room!free(); 
        ] 
    ]
]

//izgleda da se pozivaoc blokira samo dok se ne prodje guard a ne mora da ceka da se telo zavrsi
Room::[
    int ticket = N - 1; 

    *[

       ticket > 0 and (i: 0.. N - 1)Philosopher(i)?ticket() -> ticket = ticket - 1; 
       []
       (i: 0.. N - 1)Philosopher(i)?ticket() -> ticket = ticket + 1; 
    ]
]

Forks(i)::[

    int leftphil = ...; 
    int rightphil = ...; 
   
    *[

        Philosopher(leftphil)?take() -> Philosopher(leftphil)?free(); 
        []
        Philosopher(rightphil)?take() -> Philosopher(rightphil)?free(); 
    ]
]



--------------------------bag of tasks----------------------
------------------------------------------------------------

---------------integrali---------------

[Bag::Bag || (i: 1..N)Node(i)::Node]


Node::[
    double left, right; 
    Bag!getTask(); 
    Bag?getData(left, right) -> data = CALCULATE; 
    Bag!result(data); 
]


Bag::[
    double xmin, xmax, dx, F, curr; 
    F = 0; 
    curr = xmin; 
    int i = 0; 
    INIT;
    *[
        i < N and curr < xmax, (i: 1..N)Node(i)?getTask() -> [
            curr + dx <= xmax -> [ (i: 1..N)Node(i)!getData(curr, curr + dx); curr = curr + dx;]
            []
            curr + dx >xmax -> [ (i: 1..N)Node(i)!getData(curr, xmax); curr = curr + dx;]
         ]
         []
         i < N , (i: 1..N)Node(i)?result(data) -> [F = F + data; i = i + 1;] 
    ]
    STOP; 
]




-----------------------------LINDA --------------------------
-----------------------------------------------------------
-------------------------------------------------------------

----------------semafor----------------

void signal(String sem){
    out("sem"); 


} 
void wait(String sem)
{
    in("sem"); 
}



void init(unsigned int N)
{
    
    for(int i = 0; i < N; i++)
    {
        out("sem"); 
    }

}



---------------------dining philosophers-------------------

void phil(int id)
{
    while(true)
    {
        in("ticket"); 
        in("fork" + id); 
        in("fork" + (id + 1)mod N)

        eat(); 

         out("fork" + id); 
        out("fork" + (id + 1)mod N)
        out("ticket")
    
    }
}


void init(int N)
{
    for(int i = 0; i < N - 1; i++)
    {
        out("ticket"); 
    }
    for(int i = 0; i < N; i++)
    {
        eval(phil(i)); 
        out("fork" + i); 
    }
}


-----------------klijent server v1-------------------


void server(){

    int index = 1; 
    
    while(true)
    {
        in("request", index, ?request); 
        //....
        out("reponse", index, repsonse); 
        index++; 
    }
}
void client(int id)
{
    while(true)
    {
        in("index", $index); 
        out("index", index + 1); 
        //....
        out("requent", index, request); 
        in("response", index, ?response); 
    }
}
void init(int N)
{
    eval(server()); 
    out("index", 1); 

    for(int i = 0; i < N; i++)
    {
        eval(client(i)); 
    }
}






-------------------klijent server v2------------------


void init()
{

    out("number of servers", 0); 
    out("not summing"); 
    out("client index", 0); 
    out("server index", 0); 
    for(int i = 0; i < N; i++)
    {
        eval(server(i)); 
    }
      for(int i = 0; i < M; i++)
    {
        eval(client(i)); 
    }
    eval(summarizer()); 
    
}


void server(int i)
{
    int cnt = 0, serversserverindex, request; 
    in("number of servers", ?servers); 
    out("number of servers", servers + 1); 

    while(true)
    {

        if(rdp("summing"))
        {

            out("cnt" , cnt); 
            cnt = 0; 
            rd("not summing"); 
        }
        else {
            in("server index", ?serverindex); 
            out("server index", serverindex + 1); 
            in("request", serverindex, ?request); 
            //...
            out("response",serverindex  response); 
            cnt++; 
        }
    }
}

void client(int i)
{
    while(true)
    {

        in("client index", ?clientindex); 
        out("client index", clientindex + 1); 
        //....
        out("request", clientindex, request); 
        in("response", clientindex, ?response);

    }
}

void sumator()
{
    int res; 
    while(true)
    {

        res = 0; 
        in("not summing"); 
        out("summing"); 
        rd("number of servers", ?num); 
        for(int i = 0; i < num; i++)
        {
            in("cnt", ?cnt); 
            res += cnt; 
        }
        in("summing"); 
        out("not summing"); 
    }
}




--------------------cigarette smokers problem-----------------


void init(){
    eval(agent()); 

    eval(tobaccosmoker()); 
    ....
}

void agent(){
    while(true){
        int r = rand()...; 
        if(...)
        {
            out("tobacco"); 
            out("paper"); 
        }
        else if...
        else ...


        //pokupi djubre ako neko nije pokupio iz prolse iteracije da nije ni probao da dohvati
        inp("tobaccosmokertry"); 
        inp("papersmokertry"); 
        inp("filtersmokertry");

        out("tobaccosmokertry"); 
        out("papersmokertry"); 
        out("filtersmokertry"); 
        
        in("done"); 
    }
}

void tobaccosmoker(){
    while(true)
    {
        in("tobaccosmokertry"); 
        if(rdp("paper") && rdp("filter"))
        {
            in("paper"); 
            in("filter"); 
            enjoy(); 
            out("done");

        }

         
    }
}



--------------------readers writers problem -----------------



void init(){
    for(int i = 0; i < N; i++)
    {
        eval(reader()); 
    }
    for(int i = 0; i < M; i++)
    {
        eval(writer()); 
    }

    out("r", 0); 
    out("index", 0); 
    out("next", 0); 

}




void reader()
{
    int r, w, index; 
    while(true)
    {
        in("index", ?index); 
        out("index", index + 1);
        in("next", index); //kad sam ja na redu
        
        in("r", ?r); 
        out("r", r + 1); 

        out("next" , next + 1);  

        read(); 

        in("r", ?r); 
        out("r", r - 1); 
        
    }
}

void writer()
{
    int r, w, index; 
    while(true)
    {
        in("index", ?index); 
        out("index", index + 1);
        in("next", index); //kad sam ja na redu

       
        rd("r", 0);   

        write(); 

        out("next", index + 1); 
        
    }
}



----------------------problem izbora-----------------


void init(){
    for(int i = 0; i < 3; i++)
    {
        eval(player(i)); 
    }
    
}

int player(int id){
    int iteracija = 1; 
    while(true)
    {
        int choice = rand()//daje 0 ili 1 
        out("player", id, iteracija, choice); 
        out("player", id, iteracija, choice); 
        in("player",(id + 1)mod 3,  iteracija, ?choice2);
        in("player", (id + 2)mod 3, ietarcija, ?choice3); 
        iteracija++; 
        if(choice == choice2 == choice3)continue; 
        else{
            //ispisi ko je pobednik....
            break; 
        }


    }
}



--------------------------------
--------------------------------
------------2022/2023-----------


-------------------------januar 2022/2023-------------------


[(i: 1..N)Reader(i)::READER || (i: 1..M)Writer(i)::WRITER || Coord::COORD]

COORD::[
    int r; 
    r = 0; 

    *[
        (i: 1..N)Reader(i)?startRead() -> [r = r + 1; ]
        []
        (i: 1..N)Reader(i)?endRead() -> [r = r - 1;]
        []
        r = 0, (i: 1..M)Writer(i)?startWrite() -> [(i: 1..M)Writer(i)?endWrite()]
    ]
]

READER::*[

    Coord!startRead(); 
    read(); 
    Coord!endRead(); 
]

WRITER::*[
    Coord!startWrite(); 
    write(); 
    Coord!endWrite(); 
]


----------------januar 2022/2023-------------------



void init(){

 
    for(int i = 0; i < M; i++)
    {
        eval(traka(i)); 
        out("traka index", i, 0); //za vozila da se stave u red
        out("traka next", i, 0); //za ukrcavanje sledeceg iz trake 
      
    }

    eval(trajekt); 

    for(int i = 0; i < X; i++)
    {
        eval(vozilo()); 
    }  
}

void traka(int id)
{
    int izadjinext, next; 

    while(true)
    {

        in("pocni ukrcavanje", id); 
        for(int j = 0; j < N; j++)
        {

            in("traka next", id, ?next); 
            out("traka next", id, next + 1); 
            in("ukracavanje", id , next); //ukrcaj sledeceg
            out("okdaudje", id, next); //javljeno mu je da moze da udje 
            if(j == N - 1)
            {
                izadjinext = j; //cuvamo ko je prvi u toj traci koji treba da izadje
            }
        }

        //puna traka 
        out("puna traka", id); 

        //cekaj za iskrcavanje
        in("pocni iskrcavanje", id); 


        for(int j = 0; j < N; j++)
        {
            out("iskrcavanje", id, izadjinext - j); //javi sledecem da moze da izadje 
          
            in("izasao", id);  
        }

        out("prazna traka", id); 

    }
}

void trajekt(){

    int izadjinext, next; 

    while(true)
    {

        //prazan trajekt , javi trakama  
        for(int i = 0; i < M; i++)
        {
           out("pocni ukrcavanje", i); 
        }


        //sacekaj da sme trake napune
        for(int i = 0; i < M; i++)
        {
            in ("traka puna", i); 
        }
        //pun je trajekt

        prevezi(); 


        //isprazni
        for(int i = 0; i < M; i++)
        {
            out("pocni iskrcavanje", i); 
           
        }
        for(int i = 0; i < M; i++)
        {
            in("prazna traka", i); 
        }

        vratise(); 
    }
}

void vozilo(){
    int index; 

    int izabranatraka = rand() * M; 

    in("traka index", izabranatraka, ?index); 
    out("traka index", izabranatraka, index + 1); 
    out("ukracavanje", izabranatraka, index); 
    in("okdaudje", izabranatraka, index); 

    //usao na trajekt u svoju traku 

    // dok mu ne javi neko da moze da izadje 



    in("iskrcavanje", izabranatraka, index); 
    out("izasao", izabranatraka); //javi mu da sam izasao
}


---------------------------2022/2023 februar----------------

const int N = ...; 
chan request(int clientID, string operation); 
chan reply[N](string);

process Coordinator()
{
    int clientid; 
    string operation; 
    bool forks[N]; 
    for(int i = 0; i < N; i++)
    {
        forks[i] = true; 
    }

    queue<int>pending; 

    int left, right; 

    while(true)
    {
        receive request(clientid, operation); 
        left = clientid; 
        right = (clientid + 1) mod N; 

        switch(operation){
            case "pickup": {
                //ako vec neko ceka ne smem ja da krenem, zbog fifo redosleda
                if(pending.empty() == false)
                {
                    pending.add(clientid); 
                }

                else if(forks[left] == false || forks[right] == false)
                {
                    pending.add(clientid); 
                }
                else{
                    forks[left] = false; 
                    forks[right] = false; 
                    send reply[clientid]("ok"); 
                }
                break; 
            }
            case "putdown": {

                forks[left] = true; 
                forks[right] = true; 
                //vidi da li sada mozes nekoga da oslobodis 
                if(forks[pending.peek()] && forks[(pending.peek() + 1)mod N]){
                    int id = pending.remove(0); 
                    forks[id] = false; 
                    forks[(id + 1)mod N] = false; 
                    send reply[id]("ok"); 
                }
                break; 
            }
        }
    }
}


----------------------------------------------------
-------------------2022/2023 februar----------------



[Camac::CAMAC || (i: 1..N)Dete::DETE || (i: 1..M)Zena::ZENA || (i: 1..R)Muskarrac::MUSKARAC || Coord::COORD]

 
MUSKARAC:: 
*[

    Camac!enter(); 
    //usao je, i sad ceka da mu se dozvoli izlazak 
    Camac!exit(); 
]

ZENA::
*[

    Camac!enter(); 
    //usao je, i sad ceka da mu se dozvoli izlazak 
    Camac!exit(); 
    
]

DETE::
*[
    Camac!enter(); 
    //usao je, i sad ceka da mu se dozvoli izlazak 
    Camac!exit();  
]

CAMAC::
*[
    Coord!pocniVoznju(); 
    vozi(); 
    Coord!zavrsiVoznju(); 
]

CAMAC::
[

    int limit = 10; 
    int cnt = 0; 
    int m = 0; 
    int w = 0; 
    int c = 0; 


    *[
        cnt < limit, (i: 1..R)Muskarac(i)?enter() -> [m = m + 1; ]
        []
        cnt < limit and !(limit - cnt <= 2 - m), (i: 1..M)Zena(i)?enter() -> [w = w + 1; ]
        []
        cnt < limit and (m > 0 or w > 0), (i: 1..N)Dete(i)?enter() -> [c = c + 1;]
        []
        !(m = 1 and c > 0 and w == 0) and zavrsenavoznja, (i: 1..R)Muskarac(i)?exit() -> [
            m = 1 and w = 0 and c = 0 -> [cnt = 0; m = m - 1;zavrsenavonjza= false;  ]
            []
            !(m = 1 and w = 0 and c = 0) -> [m = m - 1; ]
        ]
        []
        !(m = 0 and c > 0 and w == 1) and zavrsenavoznja, (i: 1..M)Zena(i)?exit() -> 
        [
            m = 0 and w = 1 and c = 0 -> [cnt = 0; w = w - 1; zavrsenavoznja = false; ]
            []
            !(m = 0 and w = 1 and c = 0) -> [w = w - 1; ]
        ]
        zavrsenavoznja, (i: 1..N)Dete(i)?exit() -> [c = c - 1;]//ovde nema potrebe da imamo onu proveru za cnt = 0 jer dete sigurno nje poslednje 
        []
        cnt = limit  -> [Thread.sleep(...); zavrsenavoznja = true;  ]
        
        
    ]

]



------------------------2022/2023 jun----------------------



void init(int N){

    out("can enter"); 
    out("number of students", 0);
    
    
    eval(upravnik()); 


    for(int i = 0; i < N; i++)
    {
        eval(student()); 
    }

}

void upravnik(){
    while(true)
    {
        //nasla kako se pise ovo na netu
        rd("number of students", value:int : value > 50 || value == 0); 
        //simulira ulazak tako sto zabranjuje studentima da udju od sad pa dok ne izadje 
        in("can enter"); 

        //sad on treba da ceka da cnt padne na 0 ako vec nije 0
        rd("number of students", value:int: value == 0); 
        //simulira da izlazi tako sto studenti opet mogu da ulaze
        out("can enter"); 

    }
}

void student(){
    int num; 
    while(true)
    {
        in("can enter"); 
        in("number of students", ?num)
        //usao je unutra sad moze da pije
        out("number of students", num + 1); 

        stayAndDrink(); 


        //izlazi
        in("number of students", ?num)
        out("number of students", num - 1); 

    }
}



--------------------filtar----------------

chan input(char), output(char[MAXLINE]); 
process CharToLine(){

    char line[MAXLINE]; 

    int i; 
    char c; 
    while(true)
    {
        i = 0; 
        receive input(c); 
        while(c != CR && i < MAXLINE)
        {
            line[i] = c; 
            i++; 
            receive input(c); 
        }
        line[i] = EOL; 
        send output(line);
        
    }
    
}


----------------------------merge sort (filtri?)---------------------


chan in1(int), in2(int), out(int); 

process Merge{
    int val1, val2; 

    while(true)
    {
        receive in1(val1); 
        receive in2(val2); 

        while(v1 != EOS && v2 != EOS)
        {
            if(v1 < v2)
            {
                send out(val1); 
                receive in1(val1)
            }
            else{
                send out(val2); 
                receive in2(val2); 
            }
        }

        if(v2 == EOS)
        {
            while(v2 != EOS)
            {
               send  out(v2); 
                receive in2(val2); 
            }
        }

        //analogno za v1

        send out(EOS); 
    }
}

--------------------2022/2023 jun---------------
--------------filterska mreza-------------------


chan in1(int), in2(int), out(int); 

process Node{
    int val1; 
    int val2; 
    
    receive in1(val1); 
    receive in2(val2); 
    //nema while jer znam da svaki Node treba da primi samo jedan broj jer se ne prosledjuje niz nego 1 element 

    if(val1 < val2)
    {
        send out(val1); 
    }
    else {
        send out(val2); 
    }

    send out(EOS); 
    
}






------------------------2022/2023 jul-----------------
------------------------------------------------------


void lookup(string ime, string prezime, string jmbg, string datumrodjenja)
{
    string firstname, j, lastname, date; //placeholderi za podatke koji nam ne trebaju  
    int max = 0; 
    string najslicnijijmbg; 
    queue<string> izvadjeni; 
    boolean greska = false; 
    if(rdp("osoba", ?firstname, ?lastname, jmbg, ?date) == false)//pretrazujemo samo po jmbgu 
    {

        while(rdp("osoba", ime, prezime, ?j, datumrodjenja)){
            in("osoba", ime, prezime, ?j, datumrodjenja)
            int brojistihcifara = nadjibrojistihcifara(j, jmbg); 
            if(brojistihcifara > max)
            {
                max = brojistihcifara; 
                najslicnijijmbg = j; 
            }
            izvadjeni.add(j); 
           
            
        }
        //sve smo ih izvadili i nasli smo onog najslicnijeg
        //oni sad kao tamo nadju da je pogresno i ja sad treba da prepravim taj jedan a da vratim sve ostale 
        greska = proverikontrolnusumu(najslicnijijmbg);
        while(izvadjeni.empty() == false)
        {
            string broj = izvadjeni.remove(0); 
            if(broj != najslicnijijmbg)
            {
                out("osoba", ime, prezime, broj, datumrodjenja); 
            }
            else if(greska){
                string ispravljenijmbg = getispravljenijmbg(); 
               out("osoba", ime, prezime, ispravljenijmbg, datumrodjenja); 
            }
        }
        
        
    }
    if(greska == false)
    {
        vadinovidokument();
    }

    
}


---------------2022/2023 jul----------------
--------------------------------------------
const int N = ...; 
const int M = ...; 
mbx box; 
mbx teachers[N]; 
mbx parents[M]; 

void coordinator()
{
    message message; 
    queue<message> pending; 
   
    bool status; 
    int currchildren = 0; 
    int canhold = 0; 

    while(true)
    {
        if(pending.empty() == false && 
        (pending.peek().operation == "parentCome" && pending.peek().children + currChildren <= canHold) 
        || (pending.peek().operation == "teacherLeave" && canHold - pending.peek().children  >= currChildren))
        {
            //moze da se ispuni onaj koji je bio blokiran 
            message = pending.remove(0); 

            if(message.operation == "teacherLeave" ){

             
                mbx_put(message, teacher[message.id]); 
                canHold -= message.children; 
                
            }
            else if(message.operation == "parentCome")
            {
                mbx_put(message, parents[message.id]); 
                currchildren += message.children; 
            }

            continue; 
        }
        else mbx_get(message, box, INF, status); 
        


        switch(message.operation){
        case "teacherCome": 
        {
            canhold += message.children; 
            
            break; 
        }
        case "parentCome": 
        {
            if(pending.empty() == false)
            {
                pending.add(message); 
            }
            else{

                if(currchildren + message.children <= canhold)
                {
                    mbx_put(message, parents[message.id]); 
                    canhold -= message.children; 
                }
                else {
                    pending.add(message); 
                }
            }

            break; 
        }
       case "teacherLeave":
        {

            if(pending.empty() == false)
            {
                pending.add(message); 
            }
            else{
                if(canhold  - message.children  >= currchildren)
                {
                    mbx_put(message, teachers[message.id]); 
                    canhold -= message.children; 
                }
                else {
                    pending.add(message); 
                }
            }
            break; 
        }
        case "parentLeave":
        {
            currchildren -= message.children; 
           
            break; 
        }
    }
    }
}

void parent(int id, int numchildren)
{
    message message; 
    bool status; 
    while(true){

        //dolazi roditelj 
        message.id = id; 
        message.operation = "parentCome"; 
        message.children = numchildren; 
        mbx_put(message, box); 
        mbx_get(message, parents[id], INF, status); 

        dowhatever(); 

        message.id = id; 
        message.operation = "parentLeave"; 
        message.children = numchildren; 
        mbx_put(message, box); 


    }
}

void teacher(int id)
{

    
        int cantakecareof = rand(); 
        message.id = id; 
        message.operation = "teacherCome"; 
        message.children = cantakecareof; 
        mbx_put(message, box); 
        
        stay(); 

        //trazi dozvolu da izadjes
        message.id = id; 
        message.operation = "teaherLeave"; 
        message.children = cantakecareof; 
        mbx_put(message, box); 
        mbx_get(message, teachers[id], INF, status); 

    }

}


----------------------jul 2020-------------------
-------------------------------------------------


[(i: 1..T)Pesak(i)::PESAK || (i: 1..N)Automobil(i)::AUTOMOBIL || Semafor::SEMAFOR]


PESAK::*[

    Semafor!predji(); 
    Semafor?dozvola(); 
    hodajDalje(); 
]

AUTOMOBIL::*[

    Semafor!vozi(); 
    voziDalje(); 
]

SEMAFOR::[

    int zablokiranpesak = -1; 
    bool zeleno = false; 
    int prosloautomobila = 0; 
    long vremecekanjaprvogpesaka = INF; 
    long vremeKadaSeUpaliloZeleno = INF; 
    long currtime = system_current_time(); 

    *[
        //ako je crveno svetlo za pesake i nije ispunjen uslov da se upali zeleno za pesake 
        uslov1 =  zeleno == false and vremecekanjaprvogpesaka + K > currtime  and prosloautomobila < C; 
        //ako je zeleno i ako nije uspunjen uslov da se svetlo promeni u crveno 
        uslov2 = zeleno and vremeKadaSeUpaliloZeleno + G > currtime; 
        //ako je ispunjne uslov da se svetlo promeni u zeleno
        uslov3 = zeleno==false and vremecekanjaprvogpesaka + K <= currtime  and prosloautomobila >= C; 
        //ispunjen uslov da se svetlo promeni u crveno 
        uslov4 = zeleno and vremeKadaSeUpaliloZeleno + G > currtime; 
        //nije ispunjen uslov da se promeni boja semafora u bilo koju , to ima prioritet 
        uslov5 =  !uslov2 and !uslov3; 

        //ako moze da prodje auto
        uslov1 , (i : 1..N)Automobil(i)?vozi() -> 
        [
            curr_time = system_current_time();
            [pesaci > 0 -> prosloautomobila = prosloautomobila + 1; ]
        ]
        
        []
        //ako nije ispunjen uslov za menjanje boje svetla, to ima prioritet u odnosu na ovo, i ovo sme samo ako nema vec onih pesaka koji cekaju  
        uslov5 && zablokiranipesak != -1 , (i : 1..T)Pesak(i)?predji() -> [
            currtime = system_current_time();
            zeleno -> (i : 1..T)Pesak(i)!dozvola(); //pusti ga da predje kad je zeleno 
            []
            zeleno == false -> [
                vremecekanjaprvogpesaka = system_current_time(); 
                zablokiranipesak = i;
        ]
        []
        
        //ako se menja svetlo na zeleno
        uslov3 -> [
            zeleno = true; 
            //resetuj sve  
            vremecekanjaprvogpesaka = INF; 
            vremeKadaSeUpaliloZeleno = INF; 
            prosloautomobila = 0; 
            currtime = system_current_time();

        ]
        []
        //ako se svetlo menja na crveno 
        uslov4 -> [
            zeleno = false; 
            //resetuj sve 
            vremecekanjaprvogpesaka = INF; 
            vremeKadaSeUpaliloZeleno = INF; 
            prosloautomobila = 0; 
            currtime = system_current_time();
        ]
        []
        //ako vec postoje zablokirani pesaci, onda pusti njih ako moze
        //i ako nije ispunjen uslov za menjanje svetla  
        zeleno and uslov5 and zablokiranpesak != -1 -> [
             
            Pesak(zablokiranpesak)?dozvola(); 
            zablokiranipesak = -1; 
            vremecekanjaprvogpesaka = INF; 

        ]
        []
        !uslov1 and !uslov2 and !uslov3 and !uslov4  -> [
            currtime = system_current_time();
        ]
    ]

]



-----------------------2022/2023 avgust--------------------
-----------------------------------------------------------



[(i: 0..N - 1)Philosopher(i)::PHILOSOPHER(i) || (i: 0..N-1)Fork(i)]

PHILOSOPHER(i)::[

    int left = (i + 1)mod N; 
    int right = i; 
    if(i == N - 1){
        left = i; 
        right = (i + 1)mod N;//viljuske su 0 i 4 nijedna nije neparna ali poenta je da je razlit redosled nego inace :]
    } 

    *[

        THINK;
        Fork(left)!take(); 
        Fork(right)!take(); 

        EAT;

        Fork(left)!return(); 
        Fork(right)!return(); 

    ]
]

FORK(i)::[

    *[
        
        Philosopher(i)?take() -> [Philosopher(i)?return();]
        []
        Philosopher((i + 4)mod N) -> [Philosopher((i + 4)mod N)?return(); ]
    ]
]



----------------------februar 2021-------------------
-----------------------------------------------------

[Garaza::GARAZA || (i: 1..M)Automobil(i)::AUTOMOBIL]


AUTOMOBIL::*[

    Garaza!traziUlaz(); 
    //ovako sam stavila jer ne moze valjda sa [] da se pise a da ima i neki kod iznad?
    true -> [
    Garaza?mozeUlaz() -> 
    [
        ProdjiRampu(); 
        Garaza!rampaSlobodna(); 

        stojiParkiran(); 

        Garaza!traziIzlaz(); 
        Garaza?mozeIzlaz();
        Garaza!plati(); 
        Garaza!rampaSlobodna();  
    ]
    []
    Garaza?nemozeUlaz() -> OkreceSeIOdlazi(); 
    ]

]


GARAZA::[

    int cnt = 0; 
    queue<int> cekajuUlaz;  
    queue<int> cekajuIzlaz; 
    bool rampaSlobodna = true; 
 

    *[
        (i: 1..M)Automobil(i)?traziUlaz() -> [
            //ili ce moci da udje nakon sto oni pre njega udju ili nece , svakako stavljam u red jer mozda ima onih koji hoce da izadju i oni imaju prednost, tako mi je lakse da napisem kao odvojene tokove
            cnt - cekajuIzlaz.size() + cekajuUlaz.size() > N -> [Automobil(i)!nemozeUlaz();]
            []
            cnt - cekajuIzlaz.size() + cekajuUlaz.size() <= N -> [cekajuUlaz.add(i);]
        ]
        []
        cekajuIzlaz.size() > 0 || rampaSlobodna == false , (i: 1..M)Automobil(i)?traziIzlaz() -> [ cekajuIzlaz.add(i); ]
        []
        rampaSlobodna and cekajuIzlaz.size() == 0 , (i: 1..M)Automobil(i)?traziIzaz() -> [
            
            Automobil(i)!mozeIzlaz(); //odmah izadji 
            cnt--; 
            rampaSLobodna = false; 
            
        ]
        []
        //mogu da pustim nekog da udje 
        rampaSlobodna and cekajuIzlaz.size() == 0 and cekajuUlaz.size() > 0 -> [
            int idauta = cekajuUlaz.remove(0); 
            cnt++; 
            Automobil(idauta)!mozeUlaz(); 
            rampaSLobodna = false; 
           
        ]
        []
        rampaSlobodna and cekajuIzlaz.size() > 0 -> [
            int idauta = cekajuIzlaz.remove(0); 
            Automobil(idauta)!mozeIzlaz();
            cnt--; 
            rampaSLobodna = false;  
        ]
        []
        (i: 1..N)Automobil(i)?rampaSLobodna() -> [rampaSLobodna = true; ]
        []
        (i: 1..N)Automobil(i)?plati() -> [skip;]//ok platio je, ovde nista spec ne treba ig   
    ]
]


-------------------------2022/2023 avgust-----------------
----------------------------------------------------------


void init(){

    for(int i = 0; i < 10; i++)
    {
        out("moze da se dolazi", i); 
        out("za stolom", i, 0); 
    }
    eval(zaposleni()); 
    for(int i = 0; i < N; i++)
    {
        eval(osoba()); 
    }
    
}

void zaposleni(){

    int igra; 
    while(true)
    {
        //ovo je malo busy wait?? jel posotji bolji nacin 
        if(rdp("trazim igru", ?igra))
        {
            in("trazim igru", ?igra); 
            spremiIgru(igra); 
            out("dobio igru", igra); 
        }
        if(rdp("vrati igru", ?igra))
        {
            in("vrati igru", ?igra); 
            vratiIgru(igra); 
            out("vracena igra", igra); 
        }
       
    }
}

void osoba(){
    int zastolom = 0; 
    while(true)
    {
        int igra = int(rand() * 10); //daje izmedju 0 i 9 
        rd("moze da se dolazi", igra); 
        //ako si prvi trazi igru 

        in("za stolom", igra, ?zastolom);
        //ako si prvi trazi igru 
        if(zastolom == 0)
        {
            out("trazim igru", igra); 
            in("dobio igru", igra); 
        }
        //ako si poslednji koji dolazi zabrani dolazak 
        else if (zastolom == 5)
        {
            in("moze da se dolazi", igra); 
            out("u toku igra", igra); 
        }
        out("za stolom", igra, zastolom + 1); 

        //cekaj svi da sednu 
        rd("u toku  igra", igra); 
        igraj(); 

        //ustani sa stola , poslednji koji ustaje vraca igru, uklanja u toku igra i vraca da moze da se seda 
        
        in("za stolom", igra, ?zastolom); 
        if(zastolom == 1)
        {
            out("vrati igru", igra); 
            in("vracena igra", igra); 
            in("u toku igra", igra); 
            out("moze da se dolazi", igra); 
        }
        out("za stolom", igra, zastolom - 1);
    }
}


--------------------------------------------------------
--------------------septembar 2022/2023-----------------

char in(unsigned int), out(unsigned int); 

process Node{

    int val1; 
    int min = INF;
    receive in(val1); 
    while(val1 != EOS)
    {
        if(min == INF)
        {
            min = val1; 
        }
        else if(val1 > min){

            send out(val1); 
        }
        else{
            send out(min); 
            min = val1; 
        }

        receive in(val1); 

    }
    send out(min);
    send out(EOS);  
        
    
}

------------------------septrembar 2022/2023------------------
--------------------------------------------------------------

//malo je weird ali moze medvec da bude koordinator, a moze i novi proces kosnica, valjda je bolje da ima sto manje procesa 

[(i: 1..N)Pcela(i)::PCELA || Medved::MEDVED]


MEDVED::[
    int medcnt = 0; 

    *[
        medcnt != H, (i: 1..N)Pcela(i)?napraviMed() -> [medcnt = medcnt  + 1; ]
        []
        medcnt == H -> [
            EAT; 
            medcnt = 0; 
        ]
    ]
]


PCELA(i)::[

    *[
        NAPRAVI; 
        Medved!napraviMed(); 
    ]
]




---------------------------2023/2024 januar------------------


//cini mi se da je najefikasnije ne da svako komunicira sa svakim nego da neki od njih izigrava centralni server i da prima sve od oba procesa i samo da im prosledi resenje
//meni ce H da bude taj centralni i on ce samo da osalje resenje G i F na kraju, ovo je kao centralno povezano

chan chanF(int), chanG(int), chanHF(int), chanHG(int); //ovi su kao globalno vidljivi svima idk


Process F{
    int niz[x] = {...}; 
    int najmanjazajvr; 
    int status; 
    for(int i = 0; i < niz.size(); i++)
    {
        synch_send chanHF(niz[i]); 
        receive chanF(status);
        if(status == 0)break;  
    }
    synch_send chanHF(EOS); 

    //cekaj resenje
    receive chanF(najmanjazajvr);  


}


Process G{
    int niz[y] = {...}; 
    int najmanjazajvr; 
    int status; 
    for(int i = 0; i < niz.size(); i++)
    {
        synch_send chanHG(niz[i]); 
        receive chanG(status);
        if(status == 0)break;  
    }

    synch_send chanHG(EOS); 

    //cekaj resenje
    receive chanG(najmanjazajvr);  
}


Process H{
    int niz[z] = {...}; 
    int val1, val2; 
    int najmanjizajednicki= INF; 

    receive chanHF(val1); 
    receive chanHG(val2); 

    while(true)
    {
        //znam da nikad nece da dodje do EOS, sigurno cemo naci nesto pre toga
        if(val1 < val2)
        {
            synch_send chanF(1);//1 za continue 
            receive chanHF(val1); 
            
        }
        else if(val1 > val2)
        {
            synch_send chanG(1); 
            receive chanHG(val2);
       
        }
        else {
            //jednaki su 
            if(val1 in niz){
                najmanjizajednicki = val1; 
                synch_send chanF(0); 
                synch_send chanG(0);//0 za stop 
                break; 
            }
            synch_send chanF(1);//1 za continue
            receive chanHF(val1); 
            synch_send chanG(1);
            receive chanHG(val2); 
        }
    }

    synch_send chanF(najmanjizajednicki); 
    synch_send chanG(najmanjizajednicki); 


    //ne bi trebalo da ovde sada mora EOS da se salje?? to se salje kada je vise elemenata da bi se znalo kada je kraj, ali ne znam 
    //DOLIJANEE PRESUDI
}


--------------------------radjeno preko prstena----------------------

chan chanF(int), chanG(int), chanH(int); 
//kao samo F ce da moze da zakljuci da je gotovo 
Process F{
    int niz[x] = {...}; 
    int ind = 0; 
    
    while(true)
    {
        synch_send chanG(niz[ind]); 
        receive chanF(val); 
       
        if(val == niz[ind])//okrenuo je ceo krug , to je taj najmanji koji trazimo 
        {
            synch_send chanG(EOS); 
            break; 
        }
        else {
            while(niz[ind] < val)ind++; 
        }
    }
}

Process G{
    int niz[y] = {...}; 
   int ind = 0; 
    
    while(true)
    {
        receive chanG(val); 
        if(val == EOS)
        {
            synch_send chanH(EOS); 
            break; 
        }
        
        while(niz[ind] < val)ind++; 
        
        synch_send chanH(niz[ind]); 
    }
}


Process H{
    int niz[z] = {...}; 
    int ind = 0; 
    
    while(true)
    {
        receive chanH(val); 
        
   
        if(val == EOS)
        {
            break; 
        }

         while(niz[ind] < val)ind++; 
        
        synch_send chanF(niz[ind]); 
    }
}



------------------januar 2022/2023------------------

//tezak zadatak 

void init(){

    out("broj levih na zici", 0);
    out("broj desnih na zici", 0);  
    out("proslo od kad neko ceka", 0); 
    out("turn" , 0); 
    out("ceka levih", 0);
    out("ceka desnih");  
   
    for(int i = 0; i < N; i++)
    {
        eval(leviBabun()); 
    }
    for(int i = 0; i < M; i++)
    {
        eval(desniBabun()); 
    }
}

//     :]
void leviBabun()
{
    int cekalevih, cekadesnih, prosloodkadceka, turn, brojlevihnazici; 

    in("ceka levih", ?cekalevih); 
    out("ceka levih", cekalevih + 1); 

    in("turn", turn: int: turn == 0 || turn == 1); 

    rd("broj desnih na zici", 0); 
  
    in("broj levih na zici", brojlevihnazici: int: brojlevihnazici < 5); 
    out("broj levih na zici", brojlevihnazici + 1); 

    in("ceka levih", ?cekalevih); 
    out("ceka levih", cekalevih - 1); 

    rd("ceka desnih", ?cekadesnih); 

    if(cekadesnih > 0)
    {
        in("proslo od kad neko ceka", ?prosloodkadceka); 
        out("proslo od kad neko ceka", prosloodkadceka + 1); 
    }
    if(prosloodkadceka == 10 || (cekadesnih > 0 && cekalevih == 0))
    {
        out("turn", 2); 
    }
    else if(cekalevih > 0)
    {
        out("turn", 1); //ako neko sa moje strane ceka pusticu pre njega nego ono sa suprotne ako nije primoran swap
    }
    else out("turn", 0);


    predji(); 

    in("broj desnih na zici", ?brojdesnihnazici); 
    out("broj desnih na zici", brojdesnihnazici - 1); 
    

}

void desniBabun(){

     int cekalevih, cekadesnih, prosloodkadceka, turn, brojdesnihnazici; 

    in("ceka desnih", ?cekadesnih); 
    out("ceka desnih", cekadesnih + 1); 

    in("turn", turn: int: turn == 0 || turn == 2); 

    rd("broj levih na zici", 0); 
  
    in("broj desnih na zici", brojdesnihnazici: int: brojdesnihnazici < 5); 
    out("broj desnih na zici", brojdesnihnazici + 1); 

    in("ceka desnih", ?cekadesnih); 
    out("ceka desnih", cekadesnih + 1); 

    rd("ceka levih", ?cekalevih); 
    if(cekalevih > 0)
    {
        in("proslo od kad neko ceka", ?prosloodkadceka); 
        out("proslo od kad neko ceka", prosloodkadceka + 1); 
    }
    if(prosloodkadceka == 10 || (cekalevih > 0 && cekadesnih == 0))
    {
        out("turn", 1); 
    }
    else if(cekadesnih > 0)
    {
        out("turn", 2); //ako neko sa moje strane ceka pusticu pre njega nego ono sa suprotne ako nije primoran swap
    }
    else out("turn", 0);

    predji(); 

    in("broj desnih na zici", ?brojdesnihnazici); 
    out("broj desnih na zici", brojdesnihnazici - 1);

}


--------------------2023/2024 februar-----------------------
//ovo nije koa sto je zaki radio na predavanju ali ovo mi ima vise smisla??
const int R = ...; 
const int W = ...; 
chan request(int clientId, string operation); 
char readersReply[R](string reply); 
char writerReply[W](string reply); 


struct element{
    int clientID; 
    string operation; 
}

process Server{
    int clientID; 
    string operation; 
    int r = 0; 
    int w = 0; 
    bool izReda = false; 
    queue<element> q; 


    while(true)
    {
        izReda = false; 
        if(q.empty() == false && (q.peek().operation = "startRead" && w == 0 || q.peek().operation == "startWrite" && r == 0 && w  == 0))
        {
            element el = q.peek(); 
            clientID = el.clientID; 
            operation = el.operation; 
            izReda = true; 
        }
        receive request(clientID, operation); 
        switch(operation){
            case "startRead": 
            {
                if(izReda || (w == 0 && q.empty()))//ako je iz reda znamo da ce smeti da prodje 
                {
                    send readersReply[clientID]("ok"); 
                    r++; 
                }
                else {
                    q.insert(new element(clientID, operation)); 
                }
                
                break; 
            }
            case "startWrite": {
                if(izReda || (r == 0 && w == 0 && q.empty()))
                {
                    send writersReply[clientID]("ok"); 
                    w++; 
                }
                else {
                    q.insert(new element(clientID, operation)); 
                }
                break; 
            }
            case "endRead": r--; break; 
            case "endWrite": w--; break; 
        }
    }
}

process Reader(int id){

    string ack; 
    while(true)
    {
        send request(id, "startRead"); 
        receive readersReply[id](ack); 

        //dobio dozvolu 

        read(); 

        send request(id, "endRead"); 
    }
}

process Writer(int id)
{
    string ack; 
    while(true){
        send request(id, "startWrite"); 
        receive writersReply[id](ack); 
        write(); 
        send request(id, "endWrite"); 
    }
}



--------------------2023/2024 februar----------------


//ovo nije do kraja resnje ima jedna greska a to je da u procesu igrac prvi guard mora da im prioritet nad preostala dva, ne znam kako to da napisem 
[(i: 1..4)Igrac(i)::IGRAC(i) || (i: 1..4)Spil(i)::SPIL(i)]

struct Karta {
    int broj;    
    int boja;    
}



IGRAC(i)::
[
    Karta karta; 
    bool zavrseno = false; 
    set<Karta> karte;  
    int left = i; 
    int right = (i + 1)mod 4; 

    *[
        !zavrseno, (j: 1..4, j != i)Igrac(j)?zavrsio() -> 
        [
            Spil(left)!zarvenaIgra(); 
            Spil(right)!zavrsenaIgra(); 
            zavrseno = true; ]
        []
        !zavrseno and SVEKARTEISTIBROJ(karte) -> [
            zavrseno = true; 
            (j: 1..4, i != j)Igrac(j)!zavrsio(); 
        ]
        []
        !zavrseno and !SVEKARTEISTIBROJ(karte) -> 
        [
            
            karta = karte.getOne(); 
            Spil(left)!give(karta); 
            
            Spil(right)?get(); 
            Spil(right)?getData(karta); 
            [
                karta == null-> zavrseno = true; 
            
                []
                karta ->  karte.add(karta); 
            ]
                
        ]
]

Spil(i)::[
    stack<Karta> karte; 
    int left = (i + 3) mod 4; 
    int right = i; 
    Karta karta; 
    bool zavrseno = true; 

    *[
        zavrseno == false ,Igrac(left)?give(karta) -> karte.push(karta); 
        []
        Igrac(right)?give(karta) -> karte.push(karta); 
        []
         zavrseno == false ,karte.size() > 0  || zavrseno , Igrac(left)?get()  -> [

             zavrseno -> Igrac(left)!getData(null);
            []
            !zavrseno -> Igrac(left)!getData(karte.pop()); 
        ]
        []
         zavrseno == false ,karte.size() > 0 || zavrseno , Igrac(right)?get() -> [
            zavrseno -> Igrac(right)!getData(null);
            []
            !zavrseno -> Igrac(right)!getData(karte.pop()); 
        ]
        []
         zavrseno == false ,Igrac(left)?zavrsenaIgra() -> [zavrseno = true; ]
        []
         zavrseno == false ,Igrac(right)?zavrsenaIgra() -> [zavrseno = true; ]
    ]
]



-------------------2023/2024 jun-----------------------
-------------------------------------------------------


chan request(int clientId, string operation, int arg = 1); //ako se ne prosledi arg kao default je postavljeno 1 
chan reply[N](string ack); 

struct element{
    int clientId; 
    string operation; 
    int n; 
}

process Semafor{

    int clientId; 
    string operation; 
    int n; 

    int val = 0; 
    bool izReda = false; 


    while(true)
    {
        izReda = false; 
        if(!q.empty() && q.peek().n <= val)
        {
            element el = q.pop(); 
            clientId = el.clientId; 
            operation = el.operation; 
            n = el.n; 
            izReda = true; 
        }
        else receive request(clientId, operation, n); 

        switch(operation): {
            case "wait": 
            {
                if(izReda || (q.empty() && val >= n))
                {
                    send reply[clientId]("ok"); 
                    val -= n; 
                }
                else{
                    q.add(new element(clientId, operatiton, n)); 
                }

                break; 
            }
            case "signal":{
                val += n; 
                break; 
            }
        }
    }
}



----------------------jun 2023/2024------------------
//zadatak je pretezak, ne znam da li moze lakse od ovoga meni nije nista drugo palo na pamet 
//prvo sam probala fifo ali to ne moze jer sta ako dodje prvo dete npr 
void init(){

    out("ticket", N); 
    out("m", 0); 
    out("w", 0); 
    out("c", 0); 
    out("odrasli", 0); 
    out("proslo od kad ceka"); 
    out("dm", 0); 
    out("dw", 0); 
    out("turn", 0);
    out("poslednji bio", 3); //3 je neka neutralna vrednost za pocetak 
    out("dozvoljen ulaz deci") 
    
}

void woman(){

    int request, ticket, next, w; 

    while(true)
    {

        in("dw", ?dw); 
        out("dw", dw + 1); 


        in("turn", turn: int: turn == 0 || turn == 1); 
        rd("m", 0); //cekaj da nema zena unutra 
        in("ticket", ticket: int: ticket > 0); //cekaj da ima mesta
        out("ticket", ticket - 1); 
        in("odrasli", ?odrasli); 
        out("odrasli", odrasli + 1); 
        in("w", ?w); 
        in("poslednji bio", ?poslednji); 
        out("poslednji bio", 1); //1 za zene 
        out("w", w + 1); 
        in("dw", ?dw); 
        out("dw", dw - 1); 
        rd("dm", ?dm); 
        in("proslo od kad ceka", ?num) 
        if(dm > 0)
        {
          
            out("proslo od kad ceka", num + 1); 
            
        }

        //ako domar ceka pusti njega prvo, nece valjda toliko cesto da dolazi da bude izgladnjivanja ostalih.... a i ako dolazi barem ce izmedju njegovih dolazaka da prodje po 1 proces tkd je ok(jer postavlja turn na 1 ili 2 )
        if(rd("domar ceka"))
        {
            out("turn", 3); 
        }

        else if(num == 9 || (dm > 0 && dw < 0))
        {
            out("turn", 2); 
        }
        else if(dw > 0)
        {
            out("turn", 1); 
        }
        else out("turn", 0);

        if(rdp("cekam da izadju deca"))
        {
            //ne bi trebalo da ovde mora da se stavlja bilo sta za dozvoljen ulaz jer se nisat sa tim ne menja ono i dalje nije u prostoru torke samo se zamenio onaj odrastao koji ceka
            out("ne moras da cekas vise"); 
            out("cekam da izadju deca"); //onaj kog sam oslobodila uklanja ovu porukuali ja je stavljam , jer sad ja cekam 
        }
        
       
        //mogu da udjem 


       - use_toilet(); 


        in("w", ?w); 
        rd("c", ?c); 
        in("ticket", ?ticket); 
        if(w == 1 && c > 0)
        {
            in("dozvoljen ulaz deci"); 
            out("cekam da izadju deca"); 
            out("ticket", ticket); 
            in("ne moras da cekas vise"); 
            in("ticket", ?ticket); 
            in("cekam da izadju deca"); 
            out("dozvojen ulaz deci"); 
        }
        out("w", w - 1); 
        in("odrasli", ?odrasli); 
        out("odrasli", odrasli - 1); 
       
 
        out("ticket", ticket + 1); 

    }
}

void man(){

    int request, ticket, next, m; 

    while(true)
    {

        in("dm", ?dm); 
        out("dm", dm + 1); 


        in("turn", turn: int: turn == 0 || turn == 2); 
        -rd("w", 0); //cekaj da nema zena unutra 
        in("ticket", ticket: int: ticket > 0); //cekaj da ima mesta
        out("ticket", ticket - 1); 
        in("odrasli", ?odrasli); 
        out("odrasli", odrasli + 1); 
        in("m", ?m); 
        out("m", m + 1); 
        in("dm", ?dm); 
        out("dm", dm - 1); 
        rd("dw", ?dw); 

        in("poslednji bio", ?poslednji); 
        out("poslednji bio", 2); //2 za muskarce 

        in("proslo od kad ceka", ?num) 
        if(dw > 0)
        {
            out("proslo od kad ceka", num + 1); 
             
        }


        //ako domar ceka pusti njega prvo, nece valjda toliko cesto da dolazi da bude izgladnjivanja ostalih.... a i ako dolazi barem ce izmedju njegovih dolazaka da prodje po 1 proces tkd je ok(jer postavlja turn na 1 ili 2 )
        if(rd("domar ceka"))
        {
            out("turn", 3); 
        }
        else if(num == 9 || (dw > 0 && dw < 0))
        {
            out("turn", 2); 
        }
        else if(dm > 0)
        {
            out("turn", 1); 
        }
        else out("turn", 0);

        if(rdp("cekam da izadju deca"))
        {
            out("ne moras da cekas vise"); 
            out("cekam da izadju deca"); 

        }
         

        use_toilet(); 

    
      
        in("m", ?m); 
        rd("c", ?c); 
        in("ticket", ?ticket); 
        if(m == 1 && c > 0)
        {
            in("dozvoljen ulaz deci"); 
            out("cekam da izadju deca"); 
            out("ticket", ticket); 
            in("ne moras da cekas vise"); 
            in("ticket", ?ticket); 
            in("cekam da izadju deca")
            out("dozvoljen ulaz deci"); 
        }
        out("m", m - 1); 
        in("odrasli", ?odrasli); 
        out("odrasli", odrasli - 1); 
       
 
        out("ticket", ticket + 1); 
   

    }
}


void child(){
    int ticket, c, request, next; 

    while(true){

        //ako neko ceka da izadju deca, nemoj da pustas decu jer moze da se desi da je oja counter postao 10 i da vise ne sme da ulazi osoba istog pola
        // i onda ako stalno dolaze deca ta jedna odraslla osoba ce biti izgladnjivana nece moci da zavrsi
        in("dozvoljen ulaz deci"); 
        rd("odrasli", odrasli : int: odrasli > 0); 
    
        in("ticket", ticket: int: ticket > 0); //cekam da ima mesta za mene 
        out("ticket", ticket - 1); 
        out("dozvoljen ulaz deci"); 
    


        in("c", ?c); 
        out("c" , c + 1); 

      


        use_toilet(); 


        in("ticket" ,?ticket); 
        
        in("c", ?c); 
        if(c == 1 && rd("cekam da izadju deca"))
        {  
            out("ne moras da cekas vise"); 
        }
        out("c", c - 1); 
        out("ticket", ticket + 1); 

    }
}


void cleaner(){

    int request, next; 

    while(true){

      
        out("domar ceka"); 

        in("turn", 3); 
        rd("w", 0); 
        rd("m", 0); 

        clean_toilet(); 

        //pusti one koji su prvi dosli da cekaju 

        in("poslednji bio", ?poslednji); 
        if(poslednji == 1 && dm > 0)
        {
            out("turn", 2); 
        }
        else if(poslednji == 2 && dw > 0)
        {
            out("turn", 1); 
        }
        else {
            out("turn", 0);
        }
        
        in("domar ceka"); 
    }

}



------------------------jul 2023/2024------------------------

//pozvani

Module Table

    op pickup(int id); 
    op putdown(int id); 
Body 
    sem waiting[N] = {1} * N; 
Process pickup(int id){

    if(id == N - 1)
    {
        left = (id + 1) mod N; 
        right = id; 
    }
    else{
        right = (id + 1) mod N; 
        left = id; 
    }
    wait(waiting[left]); 
    wait(waiting[right]); 
    //imam obe viljuske 

}
Process putdown(int id)
{
    
    signal(waiting[id]); 
    signal(waiting[(id + 1) mod N]); 

}

End Table; 


//pozivalac 

Process Philospher(int id)
{
    while(true){
        think(); 
        call pichup(id); 
        eat(); 
        call putdown(id); 
    }
}




---------------------jul 2023/2024-------------------


void init(){

    out("cnt", 0); 
    out("m", 0); 
    out("w", 0); 
    out("c", 0); 
    
    
}

void camac(){

    while(true)
    {
        
        out("moze ulaz"); 
        rd("cnt", 10); 

        vozisee(); 

        out("moze izlaz"); 
        rd("cnt", 0);  
    }
}

void muskarac(){

    int cnt, c, m, w;


    while(true)
    {

        in("moze ulaz"); 
        in("cnt", cnt: int: cnt < 10); 
        in("m", ?m); 
        out("m", m + 1); 
        
        if(cnt < 9) 
        { 
            out("moze ulaz"); 
        }
        out("cnt", cnt + 1);



        in("moze izlaz"); 
        rd("m", ?m);
        rd("w", ?w);  
        rd("c", ?c); 
        if(c > 0 && m == 1 && w == 0)
        {
            //ne mogu da izadjem 
            out("moze izlaz");  
            in("izasla deca");
            in("moze izlaz"); 
             
            
        }
        in("cnt", ?cnt); 
        in("m", ?m); 
        out("m" , m - 1); 
         
        if(cnt > 1)
        {
            out("moze izlaz"); 
        }
        out("cnt", cnt - 1);
    }

}
void zena(){

   
    int cnt, c, m, w;


    while(true)
    {

        in("moze ulaz"); 
        rd("m", ?m); 
        in("cnt", cnt: int: cnt - m + 3 <= 10); 
        in("w", ?w); 
        out("w", w + 1); 
       
        if(cnt < 9) 
        { 
            out("moze ulaz"); 
        }
         out("cnt", cnt + 1);

        in("moze izlaz"); 
        in("w", ?w);
        rd("m", ?m);  
        rd("c", ?c); 
        if(c > 0 && m == 0 && w == 1 )
        {
            //ne mogu da izadjem 
           
            out("moze izlaz");  
            in("izasla deca");
            in("moze izlaz"); 
           
        }
        in("cnt", ?cnt);  
        in("w", ?w);
        out("w" , w - 1); 
       
        if(cnt > 1)
        {
            out("moze izlaz"); 
        }
        out("cnt", cnt - 1); 
    }

}

void dete(){

     
    int cnt, c, m, w;


    while(true)
    {

        in("moze ulaz"); 
        rd("m", ?m); 
        in("cnt", cnt: int: cnt - m + 3 <= 10 && cnt > 0); 
        in("c", ?c); 
        out("c", c + 1); 
     
        if(cnt < 9) 
        { 
            out("moze ulaz"); 
        }
        out("cnt", cnt + 1);



        in("moze izlaz"); 
        in("cnt", ?cnt); 
        in("c", ?c);
        rd("w", ?w);  
        rd("m", ?m); 

        if(c == 1 && cnt == 2)//ostao je samo jedan odrastao a ja sam jedino dete ostalo
        {
            out("izasla deca"); 
        }
        out("c" , c - 1); 
        out("cnt", cnt - 1); 
        
        out("moze izlaz"); 
        
    }

}



------------------------avgust 2023/2024-----------------------


Module Table
    op pickup(id); 
    op putdown(id); 
Body
    Process Table{
        bool forks[N] = {true} * N; 

        while(true)
        {
            in 
            pickup(id) and forks[id]  and forks[(id + 1)mod N] -> forks[id] = false; forks[(id + 1)mod N] = false; 
            []
            putdown(id) -> forks[id] = true; forks[(id + 1)mod N] = true; 
            ni
        }
    }
End Table; 


Process Philosopger(int id)
{
    while(true)
    {
        think(); 
        call pickup(id); 
        eat(); 
        call putdown(id); 
    }
}


-------------------avgust 2023/2024----------------


[(i: 1..N)Auto(i)::AUTO || (i: 1..M)Covek(i)::COVEK || Coord::COORD]


COORD::[

    queue<int> slobodni; 
    int osobaid; 
    int autoid;  
    int ceka = 0; 

    *[

        (i: 1..N)Auto(i)?slobodan() -> [slobodni.insert(i);]
        []
        slobodni.size() > 0 , (i: 1..M)Covek(i)?traziAuto() -> [

            autoid = slobodni.remove(0); 
            Covek(i)!dobioAuto(); 
            Auto(autoid)!pocniVoznju(i); 
        ]
        []
        (i: 1..N)Auto(i)?gotovaVoznja(osobaid) -> [

            Covek(osobaid)!napustiAuto(); 
            Auto(i)!izasaoPutnik(); 
        ]

    ]
]


AUTO(i)::[

    int osobaid; 
    *[
        //cekaj signal da treba da vozis 
        Coord!slobodan();
        Coord?pocniVoznju(osobaid); 

        vozi(); 

        Coord!gotovaVoznja(osobaid); 

        Coord?izasaoPutnik(); 

        vratiSe(); 
         
    ]
]

COVEK(i)::[

        razgledaj(); 

        Coord!traziAuto(); 
        Coord?dobioAuto();

        //on ne treba da ima ovde nijednu funkciju jer koliko ja kapiram njemu ce Coord javiti kad bude bila gotova voznja ot ne odredjuje posetilac

        Coord?napustiAuto(); 

        napustiPark(); 

        //ovo se desilo jednom jer kaze da kad vrati auto napusta park
]



---------------septrembar 2023/2024------------------


[Producer::PRODUCER || (i: 1..N)Consumer(i)::CONSUMER || Buffer::BUFFER]

BUFFER::[

    int ri(0..N-1); 
    int visits(0..B-1); 
    int permits(0..N - 1); 
    int wi; 
    int cnt = 0; 
    int item; 
    int buffer(0..B);

    int ind; 
    int size;
    int i;  

    *[
        cnt < B, Producer?put(item) -> [
            int i = 0; 
            *[
                i < N -> [
                    permits(i) = permits(i) + 1; 
                    i = i + 1; 
                ]

            ]
            buffer(wi)= item; 
            cnt++; 
            wi = (wi + 1) mod B;


        []
        permits(i) > 0 , (i: 1..N)Consumer(i)?get() -> [
            
                permits(i) = permits(i) - 1; 
                item = buffer(ri(i)); 
                visits(ri(i)) = visits(ri(i)) + 1; 
                [
                    visits(ri(i)) == N -> 
                    [
                        cnt--; 
                        visits(ri(i)) = 0; 
                    ]
                ]
                ri(i) = (ri(i) + 1)mod B; 
                Consumer(i)!getData(item); 

        ]    
    ]
]

PRODUCER::[

    int item; 

    *[

        item = PRODUCE; 
        Buffer!put(item); 
    ]
]

CONSUMER(i)::[

    int item; 
    *[
        Buffer!get(); 
        Buffer?getElement(item); 
        CONSUME; 
    ]
]



-----------------------ATOMIC BROADCAST PREKO LINDE----------------

void init(){

    for(int i = 0; i < B; i++)
    {
        out("visits", i, 0); 
    }
    for(int i = 0; i < N; i++)
    {
        out("permits", i, 0); 
    }

    //svaki slot u nizu je jedna torka
    for(int i = 0; i < B; i++)
    {
        out("buffer", i, 0); 
    }

    out("cnt", 0); 


    for(int i = 0; i <N; i++)
    {
        eval(consumer(i)); 
    }

    eval(producer()); 
}

void producer(){

    int wi = 0; 
    int cnt, element, permits; 

    while(true)
    {
        int item = produce(); 
        in("cnt", cnt : int: cnt < B); 
        in("buffer", wi, ?element); 
        out("buffer", wi, item); 
        for(int i = 0; i < N; i++)
        {
            in("permits", i, ?permits); 
            out("permits", i, permits + 1); 
        }
        out("cnt", cnt + 1); 
        wi = (wi + 1)mod B; 

    }
}
void consumer(int id)
{
    int ri, item, visits, cnt; 
    while(true)
    {
        in("permits", id, ?permits); 
        rd("buffer", ri, ?item); 
        in("visits", ri, ?visits); 
        if(visits == N - 1)
        {
            in("cnt", ?cnt); 
            out("cnt", cnt - 1); 
            out("visits", ri, 0); 
        }
        else{
            out("visits", ri, visits + 1); 
        }

        ri = (ri + 1) mod B; 

        consume(item); 
      
    }

}


---------------------bez one sintakse--------------------


void init()
{
    for(int i = 0; i < B; i++)
    {
        out("can produce at", i); 
    }

    for(int i = 0; i < N; i++)
    {
        eval(consumer(i)); 
    }
    eval(producer()); 
}

void producer(){

    int wi = 0; 
    while(true)
    {
        int item = produce(); 
        in("can produce at", wi); 

        for(int i = 0; i < N; i++){
            out("element", item, wi,  i); 
        }

        wi = (wi + 1)mod B; 
    }
}

void consumer(int id){

    int ri = 0; 

    while(true)
    {
        in("element", ?item, ri, id); 

        if(rd("element", ?bilosta, ri, ?bilokojiid) == false)
        {
            out("can produce", ri); 
        }
        ri = (ri + 1)mod B; 
    }
}


------------------septembar 2023/2024-------------------

void init(){

    out("request number", 0); 
    out("next" , 0); 
    for(int i = 0; i < N; i++)
    {
        out("fork", i); 
    }
}

void Philosopher(int id){
    int left = id; 
    int right = (id + 1)mod N;

    while(true){

        think(); 
        in("request number", ?request); 
        out("request number", request + 1); 

        in("next", request); 
        //posto vracam next tek nakon sto uzmme obe viljuske nece se desiti deadlock ne moze da se desi da ja zumem levu a neko mi uzme desnu i onda nista??

        in("fork", left); 
        in("fork", right); 
        out("next", request + 1); 
     

        eat(); 

        out("fork", left); 
        out("fork", right); 
    }
}



-------------------jul1 2024/2025-----------------

//trebace mi 10 procesa 
chan in1(int), in2(int), out(int); 

process Node{
    
    int val1, val2; 
    int min = INF; 

    receive in1(val1); 
    receive in2(val2); 
    while(val1 != EOS && val2 != EOS)
    {
        if(val1 < val2)
        {
            if(val1 < min)min = val1; 

        }
        else{
            if(val1 > val2)
            {
                min = val2; 
            }
        } 
        receive in1(val1); 
        receive in2(val2); 
    }

    while(val1 != EOS)
    {
        if(val1 < min)
        {
            min = val1; 
        }
        receive in1(val1); 
    }
    
    while(val2 != EOS)
    {
        if(val2 < min)min = val2; 
    }

    send out(min); 
    send out(EOS); 
}



-------------------------barber Linda----------------------------


void init(){

    
    for(int i = 0; i < 5; i++)
    {
        out("free chair"); 
    }

    out("next for haircut", 0); 
    out("request for haircut", 0); 


    for(int i = 0; i < M; i++)
    {
        eval(customer()); 
    }
    eval(barber()); 
}

void Customer(){

    int request; 

    if(inp("free chair") == false) return false; 
    //ako je bila neka slobodna uzeo je ako nije bila slobodna onda je false 
    
    //seo je , uzmi tiket da stanes u red 
    in("request for haircut", ?request); 
    out("requets for haircut", request + 1); 
    in("next for haircut", request); 
    out("cekam barbera"); 
    in("pocetak sisanja"); //ovo kao da sedne u stolicu sta znam i oslobadjam mesto u cekaonici
    out("free chair"); 

    in("kraj sisanja"); 
    out("plati"); 
    out("next for haircut", request + 1); 

}

void Barber(){

    while(true)
    {
        in("cekam barbera"); 
        out("pocetak sisanja"); 

        cutHair(); 

        out("kraj sisanja"); 

        in("plati"); 
    }
}



----------------------game of life linda---------------------

struct Sused{
    int i, j; 
}; 

void init(){


    out("najkasnija zapoceta epoha", 0); 
    out("broj postavljenih u trenutnoj epohi", N*N); 


    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            bool stanje = ...; 
            //false za mrtav, true za ziv
            out("polje", i, j, 0, stanje); 
            eval(organizam(i, j)); 
        }
    }

    eval(brojac()); 
}

void organizam(int i, int j, bool inicijalnostanje)
{
    int najkasnijazapocetaepoha, cnt; 
    bool stanje, mojestanje = inicijalnostanje;
    int zivi = 0, mrtvi = 0;  
    int mojaEpoha = 1; 
    
    Queue<Sused> susedi = ....; //inicijalizuj koji su mu susedi 
    while(true)
    {

        zivi = 0; 
        mrtvi = 0; 
        in("najkasnija zapoceta epoha" ,?najkasnijazapocetaepoha); 
        if(mojaEpoha > najkasnijazapocetaepoha){
            //updatuj najkasnije zapocetu epohu i posto svaki element stavlja po jednu poruku viska ako counter zatrazi uzmi i skloni 
            for(int i = 0; i < N; i++)
            {
                for(int j = 0; j < N; j++)
                {
                    in("stanje", i, j, najkasnijazapocetaepoha0, ?stanje); 
                }
            }

            out("najkasnija zapoceta epoha", mojaEpoha); 
        } 
        else out("najkasnija zapoceta epoha", najkasnijazapocetaepoha);

        //za 1 vise ako treba za counter
        for (int i = 0; i < susedi.length() + 1; i++)
        {
            out("stanje", i, j, mojaEpoha - 1, mojeStanje); 
        } 

        for(s in susedi) {

            in("stanje", s.i, s.j, mojaEpoha - 1, ?stanje); 
            if(stanje)zivi++; 
            else mrtvi++; 
        }

        
        if(mojestanje && (zivi > 3 || zivi < 2))
        {
            mojestanje = false; 
        }
        else if(mojestanje == false && zivi == 3)
        {
            mojestanje = true; 
        }
        out("stanje", i, j, mojaEpoha, mojestanje); 
       
        mojaEpoha++; 
    }
}

void brojac(){

    int epoha; 
    bool stanje; 
    int zivi; 
    while(true)
    {
        zivi = 0; 
        rd("najkasnija zapoceta epoha", ?epoha); 
        for(int i = 0; i < N; i++)
        {
            for(int j = 0; j < N; j++)
            {
                //ovde samo citam da bi organizam mogao da pokupi djubre bez obzira da se aktivirao counter ili ne 
                rd("stanje",i, j, epoha, ?stanje); 
                if(stanje)zivi++; 
            }
        }

        print("broj zivih organizama je " + zivi); 

        //so something with that....
    }
}



ispravljanje pogresne sintakse.... ne sme uslov u in kod linde
----------------------jun 2022/2023 ---------------------



void init(){

    //broj studenata u sobi, da li studenti smeju da udju, da li upravnik sme da udje
    out("sistem", 0, true, true); 

    for(int i = 0; i < N ; i++)
    {
        eval(student()); 
    }
    eval(upravnik()); 
}


void student(){

    int studentscnt, upravniksmedaudje; 

    while(true)
    {
        in("sistem", ?studentscnt, true, ?upravniksmedaudje); 
        if(studentscnt + 1 > 50)
        {
            out("sistem", studentscnt + 1, true, true); 
        }
        else{
            out("sistem", studentscnt + 1, true, false);
        }
        

        //napijjj see


        in("sistem", ?studentscnt, ?studentsmedaudje, ?upravniksmedaudje);
        if(studentscnt - 1 == 0 || studentscnt - 1 > 50)
        {
            out("sistem", studentscnt - 1, studentsmedaudje, true);
        } 
        else{
            out("sistem", studentscnt - 1, studentsmedaudje, false);
        }
    }
}

void upravnik()
{
    while(true)
    {
        //upravnik usao bi trebalo ovde da uvek bude false ali ajde 
        in("sistem", ?studentscnt, ?studentsmedaudje, true); 

        //unutra je 

        out("sistem", studentscnt, false, false); 

        //radi sta vec

        in("sistem", 0, false, ?upravniksmedaudje); 
        out("sistem", 0, true, true); 
    }
}


---------------------januar 2023/2024------------------

void init()
{

    bool smelevi = true; 
    bool smedesni = true; 
    int nazici = 0; 
    int cekalevih = 0, cekadesnih = 0, prosloodkadceka = 0; 
    out("rope", smelevi, smedesni, nazici, cekalevih, cekadesnih, prosloodkadceka);
    
    out("cekalevih", 0); 
    out("cekadesnih", 0); 

    for(int i = 0; i < N; i++)
    {
        eval(levibabun()); 
        eval(desnibabun()); 
    }

}

void levibabun(){


    while(true)
    {
        in("cekalevih", ?cekalevih); 
        out("cekalevih", cekalevih + 1); 
        
        in("rope", true, ?smedesni, ?nazici, ?prosloodkadceka); 
        in("cekalevih", ?cekalevih); 
        out("cekalevih", cekalevih - 1); 
        rd("cekadenih", ?cekadesnih); 

        if(cekadesnih > 0 && prosloodkadceka == 9 || nazici + 1 == 5)//ili je zica puna pa ne sme vise niko na nju trenutno dok neko ne sidje 
        {
            out("rope", false, false, nazici + 1, prosloodkadceka); 
        }
        else 
        {
            out("rope", true, false, nazici + 1, prosloodkadceka + 1); 
        }

        predji(); 

        in("rope", ?smelevi, ?smedesni, ?nazici, ?prosloodkadceka); 
        rd("cekalevih", ?cekalevih); 
        if(prosloodkadceka == 10 && nazici == 1)
        {
            //kao pusti sad desnog i resetuj ovaj counter
            out("rope", false, true, nazici - 1, 0); 
        }
        else if(nazici == 5 && prosloodkadceka < 10 && cekalevih > 0)
        {
            else out("rope", true, false, nazici - 1, prosloodkadceka); 
        }
        else out("rope", smelevi, smedesni, nazici - 1, prosloodkadceka); 
    }
}





--------------------------jul 2024/2025-------------------------


void init(){

    eval(car()); 
    for(int i = 0; i < N; i++)
    {
        eval(person()); 
    }
}
void person(){

    while(true)
    {
        razgledaj(); 
        in("free seat"); 
        if(rdp("free seat") == false)
        {
            out("full car"); 
        }

        //cekaj da bude gotova voznja

        rd("ride ended"); 
        out("izasao"); 

    }
}
void car(){

    while(true){

        for(int i = 0; i < K; i++)
        {
            out("free seat"); 
        }

        in("full car"); 
        vozi(); 
        out("ride ended"); 

        for(int i = 0; i < K; i++)
        {
            in("izasao"); 
        }
        in("ride ended"); 
    }
}


----------------------septembar 1 2024/2025-------------------

struct element 
{
    int clientid; 
    int n; 
}
chan request(int clientID, string operation, int n = 1); 
chan reply[N](string ack); 

process Semaphore{
    int clientID; 
    string operation; 
    int n; 
    int val = 0; 
    while(true)
    {
        if(q.empty() == false && q.peek().n <= val)
        {
            element el = q.remove(0); 
            clientId = el.clientid; 
            n = el.n; 
        }
        else receive request(clientID, operation, n); 

        switch(operation)
        {

            case "signal": val += n; break; 
            case "wait": 
            {

                if(izReda || (val >= n && q.empty()))
                {
                    val -= n; 
                    send reply[clientID]("ok"); 
                }
                else {
                    q.add(new element(clientId, n)); 
                }
                break; 
            }
        }
    }
}


-------------------septrembar 1 2024/2025------------------



void init(){

    out("request", 0); 
    out("next", 0);
    for(int i = 0; i < N; i++)
    {
        out("fork", i); 
    }
    for(int i = 0; i < N; i++)
    {
        eval(philosopher(i)); 
    }
}


void philosopher(int id)
{
    int left = id; 
    int right = (id + 1)mod N; 
    while(true)
    {
        think(); 
        in("request", ?request); 
        out("next", request); 

        //ne vraca odmah next jer bi u suprotnom moglo da dodje do deadlocka da on uzme levu a neko mu uzme desnu a radi se fifo!!
        in("fork", left); 
        in("fork", right); 
        out("next", request + 1); 


        eat(); 

        out("fork", left); 
        out("fork", right); 
    }
}


------------------januar 2022/2023------------------



void init()
{

    out("na trajektu", 0); 

    eval(trajekt()); 

    for(int i = 0; i < X; i++)
    {
        eval(vozilo()); 
    }

}

void trajekt(){

    while(true)
    {
        for(int i = 0; i < M; i++)
        {
            out("udji", i, 1); //moze da se udje na poziciju 1 u svakoj traci
        }

        in("na trajektu", N * M); 

        vozi(); 

        out("na trajektu", N * M); 

        for(int i = 0; i < M; i++)
        {
            out("izadji", i, N); //moze iz svake trake da izlazi onaj poslednji
        }

        in("na trajektu", 0); 
        out("na trajektu", 0); 
        
    }

}

void vozilo(){

    int mojatraka =  int(rand() * M); 

    in("udji", mojatraka, ?mojslot); 
    in("na trajektu", ?natrajektu); 
    out("na trajektu", natrajektu + 1); 
    if(mojslot != N)
    {
        out("udji", mojatraka, mojslot + 1); 
    }

    //cekaj da ti daju dozvolu da se iskrcas

    in("izadji", mojtraka, mojslot); 
    if(mojslot > 0)
    {
        out("izadji", mojatraka, mojslot - 1); 
    }

    in("na trajketu", ?natrajektu); 
    out("na trajektu", natrajektu - 1); 
}


---------------------septembar 2 2024/2025---------------------




[Coord::COORD || (i: 1..N)Writer::WRITER || (i: 1..M)Reader::READER]

COORD::[
    int r = 0; 
    int pending = -1; 
    bool oslobodjenWriter = false; 

    *[
        oslobodjenWriter -> [

            Writer(i)!canWrite();
            Writer(i)?endWrite(); 
            pending = -1; 
            oslobodjenWriter = false; 
        ]

        []
        !oslobodjenWriter && pending == -1 , (i: 1..M)Reader(i)?startRead() -> [
            r = r + 1; 
        ]
        []
        !oslobodjenWriter && pending == -1 , (i: 1..N)Writer(i)?startWrite() -> [
            r == 0 -> [Writer(i)!canWrite(); Writer(i)?endWrite()]
            []
            r > 0 -> [
                pending = i; 
            ]

        ]
        []
        /nema potreba za !oslobodjenWriter jer je nemoguca ta situacija
        (i: 1..M)Reader(i)?endRead() -> [
            r--; 
            [
                r == 0 && pending != -1 -> 
                [
                    //treba da pustis blokiranog writera, ne pustaj nista drugo osim toga sad 
                    oslobodjenWriter = true; 

                ]
        ]
    ]


]

READER::*[
    Coord!startRead();

    read(); 

    Coord!endRead(); 
]

WRITER::*[
    Coord!startWrite(); 
    Coord?canWrte();  

    write(); 

    Coord!endWrite(); 
]



------------------------septembar 2 2024/2025---------------------------

mbx ulaz[N]; 
mbx izlaz[N]; 
void Lift(){

    message message; 
    bool status; 
    int naspratu; 
    int cnt = 0; //koliko osoba je u liftu
    int uslo; 
    int izaslo; 

    while(true)
    {
        
        izaslo = 0; 

        int naspratu = int(rand() * M); 

        mbx_get(message, izlaz[naspratu], 0, status); 
        while(status)
        {
            izaslo++; 
            mbx_put(message, osoba[message.id]); 
            cnt--; 
            mbx_get(message, izlaz[naspratu], 0, status); 
        }

        for(int i = 0; i < izaslo; i++)
        {
            mbx_get(message, izlaz[naspratu], INF, status); 
        }

        //izasli su svi 

        mbx_get(message, ulaz[naspratu], 0, status); 

        while(status && cnt < M)
        {
          
            mbx_put(message, osoba[message.id]); 
            cnt++; 
            mbx_get(message, ulaz[naspratu], 0, status); 
        }

       


        voziii(); 

    }
}

mbx osoba[X]; 

void osoba(int id){

    message message; 
    bool status; 
    int naspratu = int(rand() * M); 

    while(true)
    {
        message.id = id; 
        mbx_put(message, ulaz[naspratu]); 
        mbx_get(message, osoba[id], INF, status); 
  

        naspratu = int(rand() * M); 
        message.id = id; 
        mbx_put(message, izlaz[naspratu]); 
        mbx_get(message, osoba[id], INF, status); 
        mbx_put(message, izlaz[naspratu]); 

    }

}



---------------2024/2025 oktobar1 ----------------


Module Buffer
    op put(item); 
    op get(result item);
    
Body
Process BufferProcess{

    int cnt = 0; 
    int head = 0; 
    int tail = 0; 
    int buffer[B]; 
    while(true)
    {
        in 
        put(item), cnt < B -> [

            buffer[tail] = item; 
            tail = (tail + 1) mod B; 
            cnt = cnt + 1; 
        ] 
        []
        get(item), cnt > 0 -> [
            item = buffer[head]; 
            head = (head + 1) mod B; 
            cnt = cnt - 1; 
        ]
        ni
    }
    
}

end Buffer; 


void producer(){
    while(true)
    {
        int item = produce(); 
        call put(item); 

    }
}

void consumer()
{
    while(true)
    {
        int item; 
        call get(item); 
        consume(item); 
    }
}



--------------oktobar 1 2024/2025----------------

//kako retardiran zadatak 

mbx man[N]; 
void man(){

    vector<int>rangiraneZene; 
    razgovarajuSvi(); 
    rangiraj(); 


    message.pol = "muskarac"; 
    message.id = id; 
    message.lista = rangiraneZene; 
    mbx_put(message, coord); 

    //cekaju da im koordinator javi para
    mbx_get(message, man[id], INF, status);

    int mojPar = message.id; 
}

mbx woman[N]; 
void woman(id)
{

    vector<int>rangiraniMuskarci; 
    razgovarajuSvi(); 
    rangiraj(); 
   
    message.pol = "zena"; 
    message.id = id; 
    message.lista = rangiraniMuskarci; 
    mbx_put(message, coord); 

    mbx_get(message, woman[id], INF, status);
    int mojpar = message.id;  

}

mbx coord; 

void coordinator(){
    vector<int> manWishes[N]; 
    vector<int> womanWishes[N]; 
    
    for(int i = 0; i < 2*N; i++)
    {
        mbx_get(message, coord, INF, status); 
        if(message.pol == "muskarac")
        {
            manWishes[message.id] = message.lista;  
        }
        else{
            womanWishes[message.id] = message.lista; 
        }
    }
    

    //sad ima sve informacije , i moze da napravi parove 

    vector<vector<int>> parovi = ....; 

    for(par in parovi)
    {
        message.id = par.zena; 
        mbx_put(message, man[par.muskarac]); 

        message.id = par.muskarac; 
        mbx_put(message, man[par.zena]); 
    }
}



-----------------unisex bathroom + children + domar  ispravljeno C Linda ---------------


void init(){
    int m  = 0; 
    int w = 0; 
    int c = 0; 
    bool imatiketa = true; 
    bool mozedomar = true; 
    int slobodnamesta = N; 
    out("request number", 0); 
    out("next", 0); 

    out("toilet", m, w, c, imatiketa, slobodnamesta, mozedomar); 

    for(int i = 0; i < M ; i++)
    {
        eval(man()); 
    }

    for(int i = 0; i < W; i++)
    {
        eval(woman()); 
    }

    for(int i = 0; i < C; i++)
    {
        eval(child())
    }

    eval(cleaner()); 

}


void man()
{
    while(true)
    {
        in("request number", ?request); 
        out("request number", request + 1); 
        in("next", request); 

        //ja sam na redu mogu da probam da udjem

        in("toilet", ?m, 0, ?c, true, ?slobodnamesta,  ?mozedomar);
        
        if(slobodnamesta > 1 && inp("child wants in") == true)//ako ima mesta za dete i ako neko dete hoce da udje pusti jedno, nemoj svu decu jer moze da dodje do izgladnjivanja
        {
            out("child can come"); 
            c++; 
            slobodnamesta--; 
        }
        //vidi ako neko ceka da izadju deca zameni ga a njega pusti da izadje 
        if(inp("cekam da deca izadju"))
        {
            out("ne cekaj decu vise"); 
            
        }

        if(slobodnamesta == 1)
        {
            out("toilet", m + 1, 0, c, false,  slobodnamesta - 1, false); 
        } 
        else out("toilet", m + 1, 0, c, true, slobodnamesta - 1, false); 


        use_toilet(); 


        in("toilet", ?m, ?w, ?c, ?imamesta, ?slobodnamesta, ?mozedomar); 

        if(c > 0 && m == 1)//ne mogu da izadjem
        {
            out("toilet", m, w, c, imamesta, slobodnamesta, mozedomar); 
            in("ne cekaj decu vise"); 
            in("toilet", ?m, ?w, ?c, ?imamesta, ?slobodnamesta, ?mozedomar);
        }

        if(slobodnamesta == N - 1)
        {
            out("toilet", m - 1, w, c, true, slobodnamesta + 1, true);
        }
        else{
            out("toilet", m - 1, w, c, true, slobodnamesta + 1, false);
        }
    }
}

void woman()
{
    
    while(true)
    {
        in("request number", ?request); 
        out("request number", request + 1); 
        in("next", request); 

        //ja sam na redu mogu da probam da udjem

        in("toilet", 0, ?w, ?c, true, ?slobodnamesta,  ?mozedomar);
        
        if(slobodnamesta > 1 && inp("child wants in") == true)//ako ima mesta za dete i ako neko dete hoce da udje pusti jedno, nemoj svu decu jer moze da dodje do izgladnjivanja
        {
            out("child can come"); 
            c++; 
            slobodnamesta--; 
        }

        //vidi ako neko ceka da izadju deca zameni ga a njega pusti da izadje 
        if(inp("cekam da deca izadju"))
        {
            out("ne cekaj decu vise"); 
            
        }

        if(slobodnamesta == 1)
        {
            out("toilet", 0, w + 1, c, false,  slobodnamesta - 1, false); 
        } 
        else out("toilet", 0, w + 1, c, true, slobodnamesta - 1, false); 


        use_toilet(); 


        in("toilet", ?m, ?w, ?c, ?imamesta, ?slobodnamesta, ?mozedomar); 

        if(c > 0 && w == 1)//ne mogu da izadjem
        {
            out("cekam da deca izadju"); 
            out("toilet", m, w, c, imamesta, slobodnamesta, mozedomar); 
            in("ne cekaj decu vise"); 
            in("toilet", ?m, ?w, ?c, ?imamesta, ?slobodnamesta, ?mozedomar);
        }

        if(slobodnamesta == N - 1)
        {
            out("toilet", m , w - 1, c, true, slobodnamesta + 1, true);
        }
        else{
            out("toilet", m , w - 1, c, true, slobodnamesta + 1, false);
        }
    }
}


void child()
{
    while(true)
    {
        out("child wants in"); 
        in("child can come"); 
        //odrastao je umesto deteta povecao c u torki ali sad mora dete da je smanji

        use_toilet(); 

        //child ne menja ni imamesta ni mozedomar jer ono nikad ne izlazi poslednje pa ne moze ni da promeni to 
        in("toilet", ?m, ?w, ?c, ?imamesta, ?slobodnamesta, ?mozedomar);
        if(c == 1 && inp("cekam da deca izadju"))//ako sam ja poslednje dete i neko ceka na mene oslobodi ga
        {

            out("ne cekaj decu vise"); 
        }
        out("toilet", m, w, c - 1, ?imamesta, slobodnamesta + 1, ?mozedomar);
        
    }
}

void cleaner(){
    while(true)
    {
        in("toilet", ?m, ?w, ?c, ?imamesta, ?slobodnamesta, true);

        clean(); 

        out("toilet", m, w, c, imamesta, slobodnamesta, true);
    }
}



---------------camac C Linda jul 23/24----------------


void init(){

    int w = 0; 
    int m = 0; 
    int c = 0; 
    bool imamesta = true; 
    int slobodnamesta = 10; 
    bool mozesamomusko = false;
    bool mozeulaz = true; 
    bool mozeizlaz = false; 

    out("camac", m, w, c, imamesta, slobodnamesta, mozesamomusko, mozeulaz, mozeizlaz); 

    for(int i = 0; i < M; i++)
    {
        eval(man()); 
    }

    for(int i = 0; i < W; i++)
    {
        eval(woman()); 
    }

    for(int i = 0; i < C; i++)
    {
        eval(child()); 
    }
}

void man(){
    while(true){

        //ceka i da pise mozeulaz a da ne moze izlaz sto znaci da je ukrcavanje sad 
        in("camac", ?m, ?w, ?c, true, ?slobodnamesta, ?mozesamomusko, true, false); 

        if(slobodnamesta - 2 >= 2 - m - 1 && slobodnamesta > 1 && inp("dete zeli da udje"))
        {
            out("dete moze da udje"); 
            c++; 
            slobodnamesta--; 
        }

        if(slobodnamesta == 1)
        {
            //kazi da ne moze vise ukrcavanje, u ovom trenutku ne moze ni ukrcavanje ni iskrcavanje jer se ceka da camac krene i predje reku 
            out("camac", m + 1, w, c, false, slobodnamesta - 1, false, false, false); 

        }
        else out("camac", m + 1, w, c, true, slobodnamesta - 1, mozesamomusko, true, false);



        //cekaj da iskrcavanje postane true
        in("camac", ?m, ?w, ?c, ?imamesta, ?slobodnamesta, ?mozesamomusko, false, true); 

        if(m == 1 && c > 0)
        {
            out("cekam da izadju deca"); 
            out("camac", m, w, c, imamesta, slobodnamesta, mozesamomusko, false, true); 

            in("deca izasla"); 
            in("camac", ?m, ?w, ?c, ?imamesta, ?slobodnamesta, ?mozesamomusko, false, true); 

        }

        if(slobodnamesta == 9)//ja am poslednji koji izlazi
        {
            //ne moze vise izlaz ali sad moze ulaz
            out("camac", m - 1, w, c, true, slobodnamesta + 1, false, true, false); 

        }
        out("camac", m - 1, w, c, true, slobodnamesta + 1, false, false, true); 


    

    }
}

void woman(){
    while(true){

        //ceka i da pise mozeulaz a da ne moze izlaz sto znaci da je ukrcavanje sad 
        in("camac", ?m, ?w, ?c, true, ?slobodnamesta, false, true, false); 

        //ako smem da pustim dete , jer mozda nece imati mesta za dovoljno muskaraca
        if(slobodnamesta - 2 >= 2 - m && slobodnamesta > 1 && inp("dete zeli da udje"))
        {
            out("dete moze da udje"); 
            c++; 
            slobodnamesta--; 
        }

        //od sad pa nadalje smeju smao muskarci da ulaze
        smesamomusko = (slobodnamesta - 1 == 2 - m); 

        if(slobodnamesta == 1)
        {
            //kazi da ne moze vise ukrcavanje, u ovom trenutku ne moze ni ukrcavanje ni iskrcavanje jer se ceka da camac krene i predje reku 
            out("camac", m , w + 1, c, false, slobodnamesta - 1, false, false, false); 

        }
        else out("camac", m, w + 1, c, true, slobodnamesta - 1, smesamomusko, true, false);
    
    
          //cekaj da iskrcavanje postane true
        in("camac", ?m, ?w, ?c, ?imamesta, ?slobodnamesta, ?mozesamomusko, false, true); 

        if(w == 1 && c > 0)
        {
            out("cekam da izadju deca"); 
            out("camac", m, w, c, imamesta, slobodnamesta, mozesamomusko, false, true); 

            in("deca izasla"); 
            in("camac", ?m, ?w, ?c, ?imamesta, ?slobodnamesta, ?mozesamomusko, false, true); 

        }

        if(slobodnamesta == 9)//ja am poslednji koji izlazi
        {
            //ne moze vise izlaz ali sad moze ulaz
            out("camac", m, w  - 1, c, true, slobodnamesta + 1, false, true, false); 

        }
        out("camac", m, w - 1, c, true, slobodnamesta + 1, false, false, true); 


    
    }
}


void child(){

    while(true)
    {
        out("dete zeli da udje"); 
        in("dete moze da udje"); 


        //cekkaj da mozes da izadjes 
        in("camac", ?m, ?w, ?c, ?imamesta, ?slobodnamesta, ?mozesamomusko, false, true); 

        if(c == 1 && inp("cekam da izadju deca"))
        {
            out("ne cekaj vise"); 
        }

        out("camac", m, w, c - 1, true, slobodnamesta + 1, false, false, true); 
    
    }

}


void camac(){
    while(true)
    {
         
        in("camac", ?m, ?w, ?c, false, 0, ?mozesamomusko, false, false);
    
        
        vozi(); 

        //javi da moze izlaz
        out("camac", m, w, c, false, 0, false, false, true); 
    

    }
}



-------------------oktobar 2 2024/2025-----------------

chan request(int clientId, string operation); 
chan reply[N](string ack); 


process Coordinator{
    bool forks[N] = {true} * N; 
    int clientId; 
    string operation;
    queue<int> pending; 
    bool izReda = false;  

    while(true)
    {
        izRReda = false; 
        if(pending.empty() == false && forks[pending.peek()] && forks[(pending.peek() + 1) mod N]))
        {
            izReda = true; 
            clientId = pending.remove(0); 
            operation = "pickup"; 
        }
        else receive request(clientId, operation);
        switch(operation): {
            case "pickup": {
                if (izReda || (pending.empty() && forks[clientId] && forks[(clientId + 1)mod N]))
                {
                    send reply[clientId]("ok"); 
                    forks[clientId] = false; 
                    forks[(clientId + 1) mod N] = false; 
                }
                else{
                     
                    pending.add(clientId); 

                }
                break; 
            }
            case "putdown":{

                forks[clientId] = true; 
                forks[(clientId + 1) mod N] = true;

                break; 
            }
        } 
    }
}


void philosopher(int id){
    string ack; 

    while(true)
    {
        think(); 
        send request(id, "pickup"); 
        receive reply[id](ack); 

        eat(); 

        send request(id, "putdown"); 
    }
}




-------------------oktobar 2 2024/2025--------------------

[(i: 1..N)Parent(i)::PARENT || (i: 1..M)Teacher(i)::TEACHER || Coord::COORD]

struct Zahtev{
    int id; 
    string pozivalac; 
    int brojdece = (default)0; 
}

COORD::[
    int children = 0; 
    int teachers = 0;  
    Zahtev pending = null; 
    *[

        pending == null && (i: 1..N)Parent(i)?ostaviDecu(num) -> [
            teachers * 3 < children + num -> [

                pending = new Zahtev(i, "parent", num); 
            ]
            []
            teachers * 3 >= children + num -> [
                children = children + num; 
                Parent(i)!primljenaDeca(); 
            ]
        ]
        []
        pending == null && (i: 1..M)Teacher(i)?ode() -> [
            (teachers - 1) * 3 >= children -> [
                teachers = teachers - 1; 
                Teacher(i)!dozvola(); 
            ]
            []
            (teachers - 1) * 3 < children -> [
                pending = new Zahtev(i, "teacher"); 
            ]
        ]
        []
        (i: 1..N)Parent(i)?uzmiDecu(num) -> [
            children = children - num; 
        ]
        []
        (i: 1..M)Teacher(i)?dodje() -> [
            teachers = teachers + 1; 
        ]
        []
        pending && pending.pozivalac = "parent" && pending.brojdece + children <= teachers * 3 -> [
            children = children + num; 
            Parent(pending.id)!primljenaDeca(); 
            pending = null; 
        ]
        []
        pending && pending.pozivalac = "teacher" &&  children <= (teachers - 1) * 3 -> [
            teachers = teachers - 1; 
            Teacher(pending.id)!dozvola();
            pending = null;  
        ]
    ]
]

PARENT::
[

    int num; 
    *[
        num = int(rand() * 5); 
        Coord!ostaviDecu(num); 
        Coord?primljenaDeca(); 
        
        zavrsiObaveze(); 

        Coord!uzmiDecu(num)
    ]

]

TEACHER::
[
    *[
        Coord!dodje();
        Coord?dozvola(); 
        
        cuvajDecu(); 

        Coord!ode(); 
    ]
]

----------------------------------------------------------
. (15) K3 Посматра се скуп чворова у графу који могу да комуницирају
само са својим суседима (Distributed Pairing Problem). Сваки чвор треба
да нађе чвор са којим ће се упарити. На крају поступка упаривања
сваки чвор ће или имати свог пара, или остати неупарен, али тако да ни
једна два суседна чвора не остану неупарена. Написати програм за чвор
користећи библиотеку C-Linda.

void init(){
    int graph[N][N] = ....; //adjacency matrix ko je sa kim sused
    int prvi, drugi; 
    queue<int> susedi;  

    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
       
           susedi.add(j); 
           //rezultat se biti oblika: 1 : [2, 4]
          //                          2 : [1, 5]...
        }
        out("susedi", i, ?susedi); 
      
    }
    for(int i = 0; i < N; i++)
    {
        eval(node(i)); 
    }
}

void node(int id)
{
    queue<int> susedi; 
    int mojpar = -1; 

    //neko me vec izvadio iz prostora torke sto znaci da me uzeo za para
    if(inp("susedi", id, ?susedi)){
        for(sused in susedi)
        {
            if(inp("susedi", sused, ?nebitno)){
                out("par za", sused, id); 
                break; 
            }
        }
    }
    else{
        in("par za", id, ?mojpar); 
    }

    if(mojpar == -1)
    {
        print("nemam para"); 
    }
    else print("moj par je " + mojpar); 
}


--------------------januar 2025/2026------------------


chan request[N](int clientID, string operation); 
chan reply[N](string ack); 


Process fork(int id)
{
    int pending = -1; 
    bool free = true;

    while(true)
    {
        receive request[id](clientId, operation); 
        switch(operation){
            case "pickup": 
            {

                if(free)
                {
                    free = false; 
                    synch_send reply[clientId]("ok"); 
                }
                else {
                    pending = clientId; 
                }

                break; 
            }
            case "putdown": {

                if(pending != -1)
                {
                    synch_send reply[pending]("ok"); 
                    pending = -1; 
                }
                else free = true; 
                break; 
            }
        }
        

    }
}

process Philosopher(int id)
{
    int left, right; 
    string ack; 
    if(id == N - 1)
    {
        left = (id + 1)mod N; 
        right = id; 
    }
    else{
        left = id; 
        right = (id + 1)mod N; 
    }

    while(true)
    {
        think(); 
        synch_send request[left](id, "pickup"); 
        receive reply[id](ack); 
        synch_send request[right](id, "pickup"); 
        receive reply[id](ack); 

        eat(); 

        synch_send request[right](id, "pickup"); 
        synch_send request[left](id, "pickup"); 
    }
}


-----------------------februar 2025/2026----------------------


Module Coord
    op getTicket(result ticket); 
    op startRead(ticket); 
    op endRead(); 
    op startWrite(ticket); 
    op endWrite(); 
Body
process Coordinator{

    int r = 0; 
    int w = 0; 
    int ticket = 0; 
    int next = 0; 

    while(true)
    {
        in
        startRead(myticket) and myticket == next and w == 0 -> [ r = r + 1; next = next + 1; ] 
        []
        startWrite(myticket) and myticket == next and and w == 0 and r == 0 -> [w = w + 1;] 
        []
        endRead() -> r = r - 1; 
        []
        endWrite() -> [w = w - 1;next++] 
        []
        getTicket(myticket) -> [
            myticket = ticket++; 
        ]
        ni
    }
}
end Coord; 


process Reader(){
    while(true)
    {
        int ticket; 
        call getTicket(ticket); 
        call startRead(ticket); 
        read(); 
        call endRead(); 
    }
}

process Writer(){
    while(true)
    {
        int ticket; 
        call getTicket(ticket); 
        call startWrite(); 
        write(); 
        call endWrite(); 
    }
}


-----------------februar 2025/2026-----------------


[Radnik::RADNIK || (i: 1..N)Igrac(i)::IGRAC]

RADNIK::[

    int pending(0..9)(0..N - 1); 
    int pendingHead(0..9) ; 
    int pendingTail(0..9);
    int zaStolom(0..9)(0..N - 1); 
    int zaStolomHead(0..9); 
    int zaStolomTail(0..9); 
    bool mozeNovaTura(0..9); 
    bool zapocniIgru(0..9) = true; 

    *[

        (i: 1..N)Igrac(i)?zelimDaIgram(igra) -> [
            mozeNovaTura(igra) && (zaStolomHead(igra) - zaStolomTail(igra) + N) mod N < 6 && pendingHead(igra) == pendingTail(igra) -> [  
                [
                    (zaStolomHead(igra) - zaStolomTail(igra) + N) mod N == 0 -> Igrac(i)!moramDaUzmem(false); 
                    []
                    (zaStolomHead(igra) - zaStolomTail(igra) + N) mod N > 0 -> Igrac(i)!moramDaUzmem(true);  
                ]
                zaStolom(igra)(zaStolomTail(igra)) = i;  
                zaStolomTail(igra) = (zaStolomTail(igra) + 1) mod N; 
                [
                    (zaStolomHead(igra) - zaStolomTail(igra) + N) mod N == 6 -> [
                        zapocniIgru(igra) = true; 
                        mozeNovaTura(igra) = false; 
                    ]
                ]
            ]
            []
            !(mozeNovaTura(igra) && (zaStolomHead(igra) - zaStolomTail(igra) + N) mod N < 6 &&  pendingHead(igra) == pendingTail(igra)) -> [
                pending(igra)(pendingTail(igra)) = i; 
                pendingTail(igra) = (pendingTail(igra) + 1) mod N;  
            ]
        ]
        []
        (igra: 0..9)zapocniIgru(igra) -> [
            int i = 0; 

            *[
                i < 6 -> [
                    int igrac = zaStolom(igra)(i); 
                    Igrac(igrac)!zapocniIgru(); 
                    i = i + 1; 
                ]
            ]
            zapocniIgru(igra) = false; 
        ]
        []

        (i: 1..N)Igrac(i)?napustiIgru(igra) ->
        [
            
            zaStolomHead(igra) = (zaStolomHead + 1) mod N;  
            [
                (zaStolomHead(igra) - zaStolomTail(igra) + N) mod N == 0 -> [Igrac(i)!MoramDaVratim(true);mozeNovaTura[igra] = true;] 
                []
                (zaStolomHead(igra) - zaStolomTail(igra) + N) mod N > 0 -> Igrac(i)!MoramDaVratim(false); 
            ]
            
        ] 
        []
        (i: 1..N)Igrac(i)?uzmiIgru(igra) -> [
            Igrac(i)!uzetaIgra(); 
        ]
        []
       
        []
        (i: 1..N)Igrac(i)?vratiIgru(igra) -> [
            Igrac(i)!vracenaIgra();

        ]
        []
        (i: 0..9)pendingHead(i) != pendingTail(i) && (zaStolomHead(igra) - zaStolomTail(igra) + N) mod N < 6 && mozeNovaTura(i) -> [

            [
                (zaStolomHead(igra) - zaStolomTail(igra) + N) mod N == 0 -> Igrac(i)!moramDaUzmem(false); 
                []
                (zaStolomHead(igra) - zaStolomTail(igra) + N) mod N > 0 -> Igrac(i)!moramDaUzmem(true);  
            ]
            zaStolom(igra)(zaStolomTail(igra)) = i;
            zaStolomTail(igra) = (zaStolomIgra + 1)mod N;

            [
                (zaStolomHead(igra) - zaStolomTail(igra) + N) mod N == 6 -> [
                    zapocniIgru(igra) = true; 
                    mozeNovaTura(igra) = false; 
                ]
            ]
        ]
    ]
]

IGRAC::[
    
    int igra, red;
    bool vrati, uzmi;  
    *[
        igra = int(rand() * 10); 
        Radnik!zelimDaIgram(igra);
        Radnik?moramDaUzmem(uzmi); 
        [
            uzmi -> [
                Radnik!UzmiIgru(igra); 
                Radnik?uzetaIgra(); 
            ]
        ] 
        Radnik?zapocniIgru(); 

        igraj(); 

        

        Radnik!napustiIgru(igra);
        Radnik?MoramDaVratim(vrati); 
        [
            vrati -> [
                Radnik!vratiIgru(igra); 
                Radnik?vracenaIgra(); 
            ]
        ] 

    ]
]

---------------igre linda----------------


void init(){

    for(int i = 0; i < 10; i++)
    {

        out("igra", i, true, 0 , false); 
    }

    for(int i = 0; i < N; i++)
    {
        eval(osoba()); 
    }
    eval(zaposleni()); 
}

void zaposleni(){
    while(true)
    {
        in("zahtev", igra);
        
        out("zavrsen zahtev", igra); 
    }
}

void osoba(){
    while(true)
    {
        int igra = rand()...; 
        in("igra", igra, true, ?brojigraca, false); 
        if(brojigraca == 0)
        {
            out("zahtev", igra); 
            in("obradjen zahtev", igra); 
        }
        if(brojigraca == 5)
        {
            out("igra", igra, false, brojigraca + 1, true); 
        }
        else out("igra", igra, true, brojigraca + 1, false);

     
        igraj(); 

        in("igra", igra, false, ?brojigraca, true); 
        if(brojigraca > 1)
        {

            out("igra", igra, false, brojigraca - 1, true); 
        }
        else{
            out("zahtev", igra); 
            in("obradjen zahtev", igra); 
            out("igra", igra, true, brojigraca - 1, false); 
        }


    }
}