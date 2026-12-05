#include "raylib.h"
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <stack>
#include <queue>
#include <stdexcept>
#include <iostream>
#include <memory>
using namespace std;
struct Place {const char *name,*location,*food,*history,*culture,*fact;};
const char* countries[]={"India","France","Egypt","Italy","China","Australia","USA","United Kingdom","Japan","UAE","Brazil","Greece","Russia","Canada","Singapore","Spain","Turkiye","Mexico","Peru","South Africa"};
const char* continents[]={"Asia","Europe","Africa","Europe","Asia","Oceania","North America","Europe","Asia","Asia","South America","Europe","Europe / Asia","North America","Asia","Europe","Europe / Asia","North America","South America","Africa"};
const char* capitals[]={"New Delhi","Paris","Cairo","Rome","Beijing","Canberra","Washington, DC","London","Tokyo","Abu Dhabi","Brasilia","Athens","Moscow","Ottawa","Singapore","Madrid","Ankara","Mexico City","Lima","Pretoria, Cape Town, Bloemfontein"};
Place places[]={
{"Taj Mahal","Agra, Uttar Pradesh","Agra petha","Commissioned by Shah Jahan in 1632 as a mausoleum for Mumtaz Mahal.","White marble, inlay work and symmetrical gardens.","On the Yamuna River; a UNESCO World Heritage Site."},
{"Golden Temple","Amritsar, Punjab","Amritsari kulcha and lassi","A central Sikh place of worship, also called Harmandir Sahib.","Langar offers free community meals to visitors.","The shrine stands within the Amrit Sarovar. Cover your head when visiting."},
{"Hawa Mahal","Jaipur, Rajasthan","Dal baati churma","Built in 1799 under Sawai Pratap Singh.","Pink sandstone facade with intricate lattice windows.","Its many windows allow air circulation; known as the Palace of Winds."},
{"Eiffel Tower","Paris","Crepes and baguettes","Built for the 1889 Universal Exhibition.","Iron lattice engineering became a symbol of Paris.","Located near the Seine on the Champ de Mars."},
{"Arc de Triomphe","Paris","Croissants and onion soup","Commissioned by Napoleon in 1806; completed in 1836.","A monumental arch commemorating French military history.","Stands at the western end of the Champs-Elysees."},
{"Louvre Pyramid","Paris","Macarons and pastries","Designed by I. M. Pei and opened in 1989.","Glass and metal contrast with the historic palace.","Serves as a major entrance to the Louvre museum."},
{"Great Pyramid","Giza","Koshari and ful medames","Built for Pharaoh Khufu in the third millennium BCE.","Ancient Egyptian stone construction and royal burial traditions.","Part of the Giza pyramid complex near Cairo."},
{"Great Sphinx","Giza","Taameya and baladi bread","Usually associated with Pharaoh Khafre.","A limestone sculpture with a lion body and human head.","Located on the Giza plateau beside the pyramids."},
{"Abu Simbel","Aswan Governorate","Egyptian lentil soup","Rock temples built during the reign of Ramesses II.","Colossal seated statues decorate the main temple facade.","Relocated in the 1960s to protect it from rising reservoir waters."},
{"Colosseum","Rome","Carbonara and suppli","Opened in 80 CE under Emperor Titus.","Roman amphitheatre with repeated arches and tiers.","Located in central Rome near the Roman Forum."},
{"Leaning Tower of Pisa","Pisa, Tuscany","Cecina and Tuscan bread","Construction began in 1173.","Marble bell tower with stacked arcades and a famous tilt.","Its tilt developed because of unstable ground."},
{"Pantheon","Rome","Cacio e pepe","The surviving building dates to the reign of Hadrian.","A vast concrete dome with a central open oculus.","Now a church in the historic centre of Rome."},
{"Great Wall","Northern China","Dumplings and noodles","Built and rebuilt over centuries by several dynasties.","Stone and brick fortifications follow mountain ridges.","Many famous surviving sections date to the Ming dynasty."},
{"Temple of Heaven","Beijing","Peking duck","The imperial ritual complex dates to the Ming dynasty.","Circular halls and blue roofs express traditional cosmology.","Emperors held ceremonies for good harvests here."},
{"Forbidden City","Beijing","Zhajiangmian","Completed in 1420 as an imperial palace complex.","Courtyards, red walls and yellow glazed roof tiles.","Now houses the Palace Museum."},
{"Sydney Opera House","Sydney, New South Wales","Seafood and lamingtons","Opened in 1973; designed by Jorn Utzon.","Distinctive shell-like roofs beside the harbour.","A UNESCO World Heritage Site on Bennelong Point."},
{"Harbour Bridge","Sydney, New South Wales","Meat pies and seafood","Opened in 1932.","A steel through-arch bridge connecting harbour shores.","Carries road, rail, pedestrian and cycle traffic."},
{"Uluru","Northern Territory","Damper and regional bush foods","A sandstone formation sacred to Anangu Traditional Owners.","Anangu culture and Tjukurpa are central to its significance.","Climbing is closed; visitors can explore designated paths respectfully."},
{"Statue of Liberty","New York","Bagels","Dedicated in 1886","Copper statue symbolising liberty","A gift from France"},
{"Golden Gate Bridge","San Francisco","Sourdough bread","Opened in 1937","Suspension bridge","Its colour is International Orange"},
{"Mount Rushmore","South Dakota","Chislic","Carved between 1927 and 1941","Four presidential portraits","Located in the Black Hills"},
{"Big Ben","London","Fish and chips","Clock tower completed in 1859","Gothic Revival architecture","Big Ben is the bell"},
{"Tower Bridge","London","Sunday roast","Opened in 1894","Bascule and suspension bridge","Its central spans can lift"},
{"Stonehenge","Wiltshire","Scones","Built in stages in prehistory","Megalithic stone circle","Aligned with solstice sunrise and sunset"},
{"Mount Fuji","Honshu","Hoto noodles","Sacred mountain with a long pilgrimage tradition","Volcanic cone","Japan highest mountain"},
{"Osaka Castle","Osaka","Takoyaki","First built in the 1580s","Japanese castle architecture","Current main tower is a reconstruction"},
{"Tokyo Tower","Tokyo","Sushi","Opened in 1958","Steel lattice tower","Inspired by the Eiffel Tower"},
{"Burj Khalifa","Dubai","Machboos","Opened in 2010","Tapered skyscraper","Height is 828 metres"},
{"Burj Al Arab","Dubai","Luqaimat","Opened in 1999","Sail-shaped hotel","Built on an artificial island"},
{"Dubai Frame","Dubai","Harees","Opened in 2018","Giant rectangular frame","Views of old and new Dubai"},
{"Christ the Redeemer","Rio de Janeiro","Feijoada","Completed in 1931","Art Deco statue","Stands on Corcovado"},
{"Sugarloaf Mountain","Rio de Janeiro","Pao de queijo","Cableway first opened in 1912","Granite peak","Overlooks Guanabara Bay"},
{"Maracana Stadium","Rio de Janeiro","Coxinha","Opened in 1950","Large football stadium","Hosted two World Cup finals"},
{"Parthenon","Athens","Souvlaki","Built in the fifth century BCE","Doric temple","Dedicated to Athena"},
{"Temple of Olympian Zeus","Athens","Moussaka","Completed under Hadrian","Corinthian columns","Only some columns survive"},
{"Santorini","Cyclades","Fava","Island shaped by volcanic activity","Whitewashed buildings","Known for caldera views"},
{"Saint Basil Cathedral","Moscow","Blini","Completed in 1561","Colourful onion domes","Located on Red Square"},
{"Kremlin","Moscow","Pelmeni","Current walls largely date to the late 1400s","Fortified complex","Contains historic cathedrals"},
{"Winter Palace","Saint Petersburg","Pirozhki","Completed in 1762","Baroque palace","Part of the Hermitage Museum"},
{"CN Tower","Toronto","Peameal bacon sandwich","Opened in 1976","Concrete communications tower","Has observation decks"},
{"Niagara Falls","Ontario","Butter tarts","Formed after the last ice age","Natural waterfalls","Shared with the USA"},
{"Parliament Hill","Ottawa","BeaverTails","Centre Block rebuilt after 1916 fire","Gothic Revival buildings","Peace Tower is a landmark"},
{"Merlion","Marina Bay","Chicken rice","Original statue unveiled in 1972","Lion head and fish body","Symbol of Singapore"},
{"Marina Bay Sands","Marina Bay","Laksa","Opened in 2010","Three towers supporting a skypark","Skypark resembles a ship"},
{"Supertree Grove","Gardens by the Bay","Satay","Opened in 2012","Vertical gardens","Some trees collect solar energy"},
{"Sagrada Familia","Barcelona","Pa amb tomaquet","Construction began in 1882","Gaudi designed organic forms","A basilica"},
{"Alhambra","Granada","Tapas","Major palaces built under Nasrid rulers","Islamic geometric decoration","Overlooks Granada"},
{"Plaza de Espana","Seville","Gazpacho","Built for the 1929 exposition","Regionalist architecture","Features tiled provincial alcoves"},
{"Hagia Sophia","Istanbul","Simit","Completed in 537","Byzantine dome and later minarets","Currently a mosque"},
{"Galata Tower","Istanbul","Baklava","Built in 1348","Medieval stone tower","Overlooks the Golden Horn"},
{"Cappadocia","Central Anatolia","Testi kebab","Long history of rock-cut settlements","Fairy chimneys","Known for volcanic rock formations"},
{"Chichen Itza","Yucatan","Cochinita pibil","Major Maya city","Stepped pyramid of Kukulkan","A UNESCO World Heritage Site"},
{"Palacio de Bellas Artes","Mexico City","Tacos","Opened in 1934","Art Nouveau and Art Deco","Known for murals"},
{"Teotihuacan","State of Mexico","Tamales","Ancient city flourished in first millennium CE","Large pyramids and avenues","Builders predate the Aztec empire"},
{"Machu Picchu","Cusco region","Ceviche","Built in the fifteenth century","Inca stone terraces","Located high in the Andes"},
{"Cusco Cathedral","Cusco","Chiri uchu","Completed in 1654","Colonial religious architecture","Faces Plaza de Armas"},
{"Nazca Lines","Ica region","Carapulcra","Created by ancient cultures","Large desert geoglyphs","Include animal and geometric figures"},
{"Table Mountain","Cape Town","Bobotie","Ancient sandstone mountain","Flat-topped natural landmark","Part of a national park"},
{"Cape Point","Cape Peninsula","Cape Malay curry","Historic maritime landmark","Rocky coastal headland","Not the southernmost point of Africa"},
{"Union Buildings","Pretoria","Biltong","Completed in 1913","Sandstone government complex","Designed by Herbert Baker"}
};
const char* languages[]={"Hindi, English and regional languages","French","Arabic","Italian","Mandarin Chinese","English","English","English","Japanese","Arabic","Portuguese","Greek","Russian","English and French","English, Malay, Mandarin, Tamil","Spanish","Turkish","Spanish","Spanish, Quechua, Aymara","12 official languages"};
const char* currencies[]={"Indian rupee","Euro","Egyptian pound","Euro","Yuan","Australian dollar","US dollar","Pound sterling","Yen","UAE dirham","Real","Euro","Ruble","Canadian dollar","Singapore dollar","Euro","Turkish lira","Mexican peso","Sol","Rand"};
const char* festivals[]={"Diwali","Bastille Day","Eid","Carnevale","Spring Festival","Australia Day","Thanksgiving","Bonfire Night","Hanami","Eid","Carnival","Greek Orthodox Easter","Maslenitsa","Canada Day","National Day","La Tomatina","Republic Day","Day of the Dead","Inti Raymi","Heritage Day"};
const char* dishDetails[]={
"Ash gourd cooked in sugar syrup, often flavoured with rose water.",
"Stuffed flatbread baked until crisp, served with chickpeas; lassi is a yogurt drink.",
"Baked wheat balls with lentils and sweet crumbled wheat.",
"Thin pancakes with sweet or savoury fillings; baguettes are crusty bread.",
"Buttery layered pastry and slow-cooked onion soup with cheese.",
"Almond meringue sandwich cookies with a creamy filling.",
"Rice, lentils, pasta and tomato sauce; ful is stewed fava beans.",
"Fava bean fritters served with traditional flatbread.",
"Red lentils simmered with vegetables and spices.",
"Pasta with eggs, pecorino and cured pork; suppli are fried rice balls.",
"A savoury chickpea flour pancake served with Tuscan bread.",
"Pasta tossed with pecorino cheese and black pepper.",
"Filled dough parcels and wheat noodles in many regional styles.",
"Roast duck with crisp skin, thin pancakes and sauce.",
"Wheat noodles with a savoury fermented bean sauce.",
"Fresh seafood and sponge cakes coated in chocolate and coconut.",
"Savoury pastry pies with meat filling, alongside local seafood.",
"Simple bread traditionally baked over coals; bush foods vary by community.",
"Ring-shaped boiled and baked bread, often served with cream cheese.",
"Bread fermented with a natural starter for a tangy flavour.",
"Small cubes of seasoned meat, traditionally served on skewers.",
"Battered fried fish served with thick-cut potatoes.",
"Roasted meat with vegetables, potatoes and gravy.",
"Small baked cakes often served with jam and clotted cream.",
"Thick flat noodles simmered with vegetables in miso broth.",
"Round batter snacks filled with octopus and topped with sauce.",
"Vinegared rice paired with seafood, vegetables or other toppings.",
"Spiced rice cooked with meat or fish and aromatic seasonings.",
"Small fried dough balls often drizzled with date syrup.",
"Wheat and meat cooked slowly into a smooth savoury porridge.",
"Black bean stew traditionally served with rice and accompaniments.",
"Small chewy cheese breads made with cassava starch.",
"Fried teardrop-shaped snacks filled with shredded chicken.",
"Grilled meat skewers often served with pita and vegetables.",
"Layered aubergine and minced meat baked with a creamy topping.",
"A smooth yellow split-pea puree served with olive oil.",
"Thin pancakes served with sweet or savoury toppings.",
"Small boiled dumplings typically filled with minced meat.",
"Baked or fried buns with fillings such as cabbage or meat.",
"Cured pork loin rolled in cornmeal and served in a bun.",
"Small pastry shells filled with a sweet buttery syrup.",
"Flat fried pastries often topped with cinnamon sugar.",
"Poached chicken served with fragrant rice and dipping sauces.",
"Spicy noodle soup, often made with coconut milk and seafood.",
"Grilled skewers served with a peanut-based sauce.",
"Bread rubbed with ripe tomato and dressed with olive oil.",
"Small savoury dishes shared as snacks or a meal.",
"Chilled soup made with tomatoes, peppers and other vegetables.",
"A circular sesame-coated bread commonly sold as street food.",
"Layered pastry with nuts and sweet syrup.",
"Meat and vegetables slow-cooked in a sealed clay pot.",
"Pork marinated with achiote and citrus, traditionally slow-cooked.",
"Tortillas folded around varied fillings and served with salsa.",
"Steamed maize dough with fillings wrapped in corn husks or leaves.",
"Fresh fish cured in citrus juice with onion and chilli.",
"A festive Cusco platter combining several meats, maize and other foods.",
"A hearty stew made with dried potatoes, spices and often pork.",
"Spiced minced meat baked with an egg-based topping.",
"A fragrant curry reflecting Cape Malay culinary traditions.",
"Seasoned air-dried meat, commonly eaten as a snack."
};
const char* heritageDetails[]={
"The complex includes a mosque, gateway and formal gardens; the mausoleum is the centrepiece.",
"The gold-covered shrine is reached by a causeway across the sacred pool; visitors from all backgrounds are welcome.",
"The five-storey facade allowed royal women to observe street life while maintaining privacy.",
"Gustave Eiffel's company built the tower, which was initially intended as a temporary exhibition structure.",
"The arch contains the Tomb of the Unknown Soldier and overlooks a major ceremonial avenue.",
"The pyramid connects visitors to underground museum circulation beneath the courtyard.",
"Its original smooth limestone casing has largely disappeared; it is the largest of the Giza pyramids.",
"The monument was carved from the bedrock of the plateau and has undergone conservation over centuries.",
"The smaller temple honours Nefertari and the goddess Hathor; the complex was moved to higher ground.",
"Its seating and passageways illustrate Roman engineering and the organisation of public spectacles.",
"The tower is part of the cathedral square, alongside the cathedral and baptistery.",
"The dome's oculus admits daylight and rain; the interior floor has drainage openings.",
"The wall is a network of structures rather than one uninterrupted wall.",
"The Hall of Prayer for Good Harvests is a prominent landmark within the landscaped complex.",
"The palace served Ming and Qing emperors and contains ceremonial halls and residential courtyards.",
"The performing arts complex is recognised for its distinctive roof geometry and harbour setting.",
"The bridge links central Sydney with the North Shore and is a major city landmark.",
"The surrounding national park is jointly managed with Anangu Traditional Owners.",
"The statue stands on Liberty Island and was designed by Frederic Auguste Bartholdi.",
"The bridge spans the Golden Gate strait, linking San Francisco with Marin County.",
"The Black Hills are sacred to Lakota people; the monument has a contested history.",
"The tower is officially named Elizabeth Tower and forms part of the Palace of Westminster.",
"The bridge combines Victorian engineering with two distinctive stone-clad towers.",
"The monument forms part of a wider prehistoric ceremonial landscape.",
"The mountain is a UNESCO cultural heritage site associated with art and pilgrimage.",
"The castle grounds feature massive stone walls, moats and a museum in the reconstructed tower.",
"The tower has observation decks and has served broadcasting functions.",
"Its stepped design reduces wind effects and accommodates observation decks.",
"The hotel's silhouette is inspired by a sail and is a prominent coastal landmark.",
"The structure frames contrasting views of historic neighbourhoods and modern skyscrapers.",
"The statue overlooks the city from a mountain within Tijuca National Park.",
"Visitors can see the city and bay from the mountain's cable car viewpoints.",
"The stadium is associated with Brazilian football and major international sporting events.",
"The temple stands on the Acropolis and was constructed during classical Athens.",
"The surviving columns demonstrate the scale of a temple completed in the Roman period.",
"The island's settlements overlook a caldera formed through volcanic activity.",
"The cathedral consists of multiple chapels with distinctive colourful roofs.",
"The complex overlooks the Moskva River and includes palaces and government buildings.",
"The palace was an imperial residence and now contains museum collections.",
"The tower was built for telecommunications and offers panoramic city views.",
"The falls consist of Horseshoe, American and Bridal Veil falls.",
"The parliamentary complex overlooks the Ottawa River and includes ceremonial grounds.",
"The fish body recalls Singapore's maritime origins and the lion refers to its name.",
"The elevated SkyPark links three hotel towers overlooking the bay.",
"The structures support plants and are part of a large waterfront garden.",
"The basilica is associated with Antoni Gaudi and features elaborate symbolic facades.",
"The palace complex includes courtyards, gardens and intricate plasterwork.",
"A semicircular building surrounds a canal and bridges in Maria Luisa Park.",
"The building has served as a cathedral, mosque and museum at different times.",
"The tower was built during the Genoese period and has served several purposes.",
"Rock-cut churches and underground settlements reflect the region's long history.",
"The archaeological site includes a ball court, temples and astronomical associations.",
"The cultural venue houses murals and hosts music, dance and other performances.",
"The Avenue of the Dead links major ceremonial structures in the ancient city.",
"Stone buildings and agricultural terraces demonstrate Inca adaptation to mountain terrain.",
"The cathedral houses religious artworks and reflects the city's colonial history.",
"The figures were made by removing darker surface stones to reveal lighter ground.",
"The mountain supports distinctive fynbos vegetation and overlooks the city and ocean.",
"The headland forms part of Table Mountain National Park and has historic lighthouses.",
"The complex houses executive government offices and overlooks Pretoria."
};

struct CulturalProfile {const char *date,*dress,*dance,*experience;};
const CulturalProfile profiles[]={
{"1632-1653 approximately; Shah Jahan","Agra and Braj: sari, kurta and embroidered festive clothing","Braj Raslila and Kathak traditions","Marble inlay workshops and Mughal gardens"},
{"1588-1604; Guru Arjan oversaw the shrine; later gilding under Maharaja Ranjit Singh","Punjabi salwar kameez, phulkari and turbans","Bhangra and Giddha; Sikh devotional kirtan at the shrine","Langar, seva and respectful worship"},
{"1799; Sawai Pratap Singh; Lal Chand Ustad","Rajasthani ghagra, odhni and colourful safas","Ghoomar and Kalbelia","Jaipur bazaars, block printing and blue pottery"},
{"1887-1889; Gustave Eiffel's company","Parisian tailoring and historical regional costumes","French musette and cancan stage traditions","Seine walks and engineering exhibitions"},
{"1806-1836; commissioned by Napoleon","French ceremonial uniforms and historic regional dress","French folk dances and musette","Ceremonial avenue and memorial traditions"},
{"1989; I. M. Pei","Parisian fashion and couture","Ballet and contemporary dance","Museum collections and historic courtyards"},
{"Around 2600 BCE; Khufu","Egyptian galabeya and regional embroidered garments","Saidi folk dance and traditional music","Ancient funerary architecture and plateau archaeology"},
{"Around 2500 BCE; commonly attributed to Khafre","Egyptian galabeya and shawls","Egyptian folk dance and oud music","Limestone sculpture and conservation"},
{"13th century BCE; Ramesses II","Nubian embroidered garments and robes","Nubian group dances and percussion","Nubian heritage and relocated rock temples"},
{"70-80 CE; Vespasian and Titus","Historic Roman tunics; modern Italian regional costumes","Saltarello folk dance","Roman public architecture and archaeology"},
{"1173-1372 approximately; multiple builders","Tuscan historical festival costumes","Tuscan folk dances","Cathedral square and medieval craftsmanship"},
{"Around 118-128 CE; Hadrianic rebuilding","Italian regional festive clothing","Saltarello and classical music","Concrete dome and historic religious use"},
{"Multiple periods; major surviving sections 1368-1644","Hanfu and other regional Chinese garments","Dragon and lion dance traditions","Mountain landscapes and historic fortifications"},
{"1420; Yongle emperor; later rebuilding","Hanfu and historical imperial robes","Chinese classical dance and court music","Imperial ritual landscapes"},
{"1406-1420; Yongle emperor","Historical Ming and Qing court clothing","Chinese opera and classical dance","Palace collections and ceremonial courtyards"},
{"1959-1973; Jorn Utzon","Contemporary Australian dress; diverse community traditions","Ballet and contemporary performance","Concerts and harbour architecture"},
{"1923-1932; Dorman Long and engineering teams","Australian bushwear and contemporary clothing","Bush dance and multicultural performance","Harbour views and bridge engineering"},
{"Natural sandstone formation; rocks deposited hundreds of millions of years ago","Anangu clothing traditions vary; no single costume","Anangu ceremonial traditions; some knowledge is restricted","Respect Traditional Owners and designated visitor areas"},
{"1886 dedication; Frederic Auguste Bartholdi","New York multicultural fashion","Broadway dance and jazz","Immigration history and harbour views"},
{"1933-1937; Joseph Strauss and engineering team","Bay Area casual and multicultural dress","Jazz and contemporary dance","Coastal views and suspension engineering"},
{"1927-1941; Gutzon Borglum and team","Lakota regalia is culturally specific; not everyday clothing","Lakota powwow traditions where publicly shared","Black Hills history includes Indigenous perspectives"},
{"1859; Charles Barry and Augustus Pugin associated with the design","British ceremonial and historic regional dress","Morris dancing and theatre","Westminster architecture and parliamentary history"},
{"1886-1894; Horace Jones and John Wolfe Barry","Victorian historical dress","English folk dance and music","Bridge exhibitions and Thames views"},
{"Around 3000-1600 BCE; prehistoric communities","Prehistoric clothing is inferred from archaeology","Modern solstice gatherings; ancient dances unknown","Prehistoric ceremonial landscape"},
{"Natural volcano; last eruption 1707-1708","Kimono and yukata","Bon Odori and traditional music","Pilgrimage, seasonal views and mountain conservation"},
{"1583 original; Toyotomi Hideyoshi; current tower 1931","Kimono and festival happi coats","Bon Odori and Osaka festival music","Castle museum and moats"},
{"1958; Tachu Naito","Kimono and yukata","Japanese classical dance and modern performance","City views and broadcasting history"},
{"2004-2010; Adrian Smith and engineering teams","Kandura and abaya among Emirati traditions","Al Ayyala performance","Modern skyline and observation decks"},
{"1994-1999; Tom Wright","Emirati kandura and abaya","Al Ayyala and traditional poetry","Coastal architecture and hospitality"},
{"2018 opening; design by Fernando Donis","Emirati traditional clothing","Al Ayyala and heritage performances","Old and new Dubai viewpoints"},
{"1922-1931; Heitor da Silva Costa and collaborators","Carioca carnival costumes and everyday diverse dress","Samba","Corcovado views and Tijuca forest"},
{"Natural rock peak; cableway opened 1912","Rio carnival clothing and beachwear","Samba and choro music","Bay scenery and cable car heritage"},
{"1950 opening","Football jerseys and carnival costumes","Samba and stadium music","Brazilian football culture"},
{"447-432 BCE; Ictinus and Callicrates","Greek regional embroidered costumes","Kalamatianos and syrtos","Acropolis archaeology"},
{"Begun 6th century BCE; completed 131-132 CE under Hadrian","Greek regional festive clothing","Syrtos and traditional music","Corinthian columns and ancient Athens"},
{"Natural volcanic island; major Bronze Age eruption around 1600 BCE","Cycladic regional festive clothing","Island syrtos and traditional music","Caldera settlements and archaeology"},
{"1555-1561; commissioned by Ivan IV","Sarafan and kokoshnik in historical folk dress","Khorovod and Russian folk dance","Red Square and colourful chapels"},
{"Current walls largely 1485-1495; Ivan III era","Historical Russian folk clothing","Khorovod and folk music","Historic fortified complex"},
{"1754-1762; Bartolomeo Rastrelli","Historical imperial dress and Russian folk garments","Ballet and classical music","Hermitage art collections"},
{"1973-1976; Canadian National Railway project","Multicultural Canadian dress","Multicultural dance and music","Telecommunications and city views"},
{"Natural falls formed roughly 12,000 years ago","Regional and multicultural Canadian clothing","Public folk and multicultural performances","Great Lakes water system and conservation"},
{"Centre Block rebuilt 1916-1920; Peace Tower completed 1927","Canadian ceremonial and multicultural clothing","Canadian folk and multicultural dance","Parliamentary architecture"},
{"1972 original statue; relocated in 2002","Baju kurung, cheongsam and sari among diverse traditions","Malay zapin, Chinese dance and Bharatanatyam","Maritime symbolism and waterfront"},
{"2010 opening; Moshe Safdie","Singapore's diverse festive clothing","Multicultural dance and music","SkyPark and modern urban design"},
{"2012 opening; Gardens by the Bay project","Baju kurung, sari and other festive garments","Malay, Chinese and Indian performance traditions","Urban horticulture and sustainability"},
{"1882 construction began; Antoni Gaudi joined in 1883","Catalan traditional dress including barretina","Sardana","Symbolic facades and ongoing construction"},
{"Main Nasrid palaces 13th-14th centuries","Andalusian festive clothing","Flamenco","Courtyards, water and geometric decoration"},
{"1929 exposition; Anibal Gonzalez","Andalusian flamenco dress","Flamenco and sevillanas","Ceramic tiles and regional architecture"},
{"532-537; Justinian I; Anthemius and Isidore","Turkish regional garments and modest mosque attire","Turkish folk dances and classical music","Byzantine and Ottoman architectural layers"},
{"1348; Genoese community","Turkish regional festive clothing","Horon and other Turkish folk dances","Historic district and panoramic views"},
{"Natural volcanic landscape; settlements developed over centuries","Anatolian regional woven garments","Halay and regional folk music","Rock-cut churches and settlements"},
{"Major development around 600-1200 CE; Maya communities","Yucatecan huipil and ternos","Jarana yucateca","Maya architecture and archaeology"},
{"1904-1934; Adamo Boari and Federico Mariscal","Mexican regional embroidered clothing","Ballet folklorico","Murals and performing arts"},
{"Around 100 BCE-550 CE; ancient urban communities","Central Mexican regional woven clothing","Modern regional folk dance; ancient dances uncertain","Urban archaeology and monumental avenues"},
{"Around 1450; associated with Pachacuti","Andean woven ponchos and regional skirts","Huayno and Andean music","Inca terraces and mountain conservation"},
{"1560-1654; colonial construction","Cusco woven clothing and festive garments","Andean dances and festival music","Religious art and historic plaza"},
{"Around 500 BCE-500 CE; Paracas and Nazca traditions","Historic textiles and modern regional garments","Regional Peruvian folk dance; ancient dances unknown","Desert geoglyph preservation"},
{"Natural mountain; sandstone deposited hundreds of millions of years ago","Cape Town's diverse cultural clothing","Cape minstrel music and diverse dance traditions","Fynbos biodiversity and mountain trails"},
{"Natural headland; historic lighthouse opened 1859","Cape regional and multicultural clothing","Cape folk and multicultural performance","Coastal biodiversity and maritime history"},
{"1910-1913; Herbert Baker","South African diverse traditional and ceremonial clothing","Regional traditions including gumboot dance","Government architecture and public gardens"}
};
static_assert(sizeof(profiles)/sizeof(profiles[0])==60,"All destinations need profiles");

// A reusable, owning linked list for the current session's discoveries.
template<class T> class TravelHistory {
    struct Node { T value; Node* next; explicit Node(const T& v):value(v),next(nullptr){} };
    Node* head=nullptr;
    static int length(const Node* p){ return p ? 1+length(p->next) : 0; }
public:
    TravelHistory()=default;
    TravelHistory(const TravelHistory&)=delete;
    TravelHistory& operator=(const TravelHistory&)=delete;
    ~TravelHistory(){ while(head){ Node* old=head; head=head->next; delete old; } }
    void add(const T& value){ Node* node=new Node(value); node->next=head; head=node; }
    int size() const { return length(head); }
};
// Polymorphic challenge rules: each difficulty supplies its board size.
class Challenge { public: virtual int size() const=0; virtual ~Challenge()=default; };
class HeritageChallenge : public Challenge {
    int difficulty;
public: explicit HeritageChallenge(int d):difficulty(d){} int size() const override {return 3+difficulty;}
};
struct Result { int destination; float seconds; };
void loadProgress(bool (&visited)[60]) {
    std::ifstream f("worldquest_save_60.txt"); if(!f) return;
    bool temporary[60]={};
    for(bool& v:temporary) if(!(f>>v)) throw std::runtime_error("Invalid save data");
    std::copy(temporary,temporary+60,visited);
}
void saveProgress(const bool (&visited)[60]) {
    std::ofstream f("worldquest_save_60.txt");
    for(bool v:visited) f<<v<<' ';
    if(!f) throw std::runtime_error("Unable to save progress");
}
class Puzzle {
 vector<int> a;
 stack<int> undoHistory;
 bool recording=false;
 int n=3,z=0;
 public: int blank() const {return z;} int moves=0;
 int size()const{
return n;
}
 int tile(int i)const{
return a[i];
}
 bool adjacent(int i)const{
return abs(i/n-z/n)+abs(i%n-z%n)==1;
}
 void move(int i){
if(i>=0&&i<n*n&&adjacent(i)){

if(recording) undoHistory.push(z);
 swap(a[i],a[z]);
z=i;
moves++;
}
}
 bool solved()const{
for(int i=0;
i<n*n-1;
i++)if(a[i]!=i+1)return false;
return a.back()==0;
}
 void undo(){ if(!undoHistory.empty()){ int old=undoHistory.top(); undoHistory.pop(); swap(a[old],a[z]); z=old; moves++; } }
 void reset(const Challenge& challenge){reset(challenge.size());}
 void reset(int s){
 recording=false; undoHistory=stack<int>();
n=s;
a.clear();

for(int i=1;
i<n*n;
i++)a.push_back(i);
a.push_back(0);
z=n*n-1;
int prev=-1;
for(int k=0;
k<(n==3?12:n==4?24:40);
k++){
vector<int> v;
for(int i=0;
i<n*n;
i++)if(adjacent(i)&&i!=prev)v.push_back(i);
prev=z;
move(v[GetRandomValue(0,(int)v.size()-1)]);
}
if(solved())move(z-1);
moves=0;
}
}
;

void cube(float x,float y,float z,float w,float h,float d,Color c){DrawCube({x,y,z},w,h,d,c);DrawCubeWires({x,y,z},w,h,d,Fade(BLACK,.18f));}
void international(int l){Color stone={218,185,139,255};
 switch(l){
 case 3: for(int i=0;i<9;i++){float w=8-i*.82f; for(int x:{-1,1})for(int z:{-1,1})cube(x*w/2,i+.5f,z*w/2,.38f,1.1f,.38f,DARKBROWN);if(i%2==0)cube(0,i+.2f,0,w,.22f,w,BROWN);} DrawCylinder({0,9,0},0,.35f,2,12,DARKGRAY);break;
 case 4: for(int x:{-1,1})cube(x*3,3,0,2.5f,6,3,stone);cube(0,6,0,8.5f,2,3.5f,stone);cube(0,7.2f,0,9,.4f,4,BEIGE);break;
 case 5: DrawCylinder({0,0,0},0,6,7,4,SKYBLUE);for(int x:{-1,1})cube(x*7,2,-3,4,4,7,stone);break;
 case 6: DrawCylinder({0,0,0},0,8,8,4,stone);DrawCylinder({8,0,-4},0,3,3,4,BEIGE);break;
 case 7: cube(0,1,0,5,2,9,stone);cube(0,1,5,5,1.5f,4,stone);DrawSphere({0,3,2},1.6f,stone);cube(0,4,2,3,2,2,stone);break;
 case 8: cube(0,4,-2,13,8,4,stone);for(int i=0;i<4;i++){float x=-4.5f+i*3;cube(x,1.4f,1,2.2f,2.8f,2,BEIGE);cube(x,4,0,2,3,2,stone);DrawSphere({x,6,0},1,stone);}break;
 case 9: for(int k=0;k<3;k++)for(int i=0;i<24;i++){float a=i*6.283185f/24;cube(cosf(a)*6,k*1.7f+.85f,sinf(a)*4,.65f,1.7f,.65f,stone);cube(cosf(a)*6,k*1.7f+1.6f,sinf(a)*4,1.6f,.3f,1.3f,BEIGE);}break;
 case 10: for(int k=0;k<7;k++){float x=k*.22f;DrawCylinder({x,static_cast<float>(k),0},2,2,.85f,24,RAYWHITE);DrawCylinder({x,k+.85f,0},2.15f,2.15f,.15f,24,GRAY);for(int i=0;i<12;i++){float a=i*6.283185f/12;DrawCylinder({x+cosf(a)*2,static_cast<float>(k), sinf(a)*2},.13f,.13f,.85f,8,BEIGE);}}break;
 case 11: DrawCylinder({0,0,-2},4,4,4,32,stone);DrawSphere({0,4,-2},4,BEIGE);for(int i=-3;i<=3;i++)DrawCylinder({i*1.2f,0,4},.3f,.4f,4,12,RAYWHITE);DrawCylinder({0,4,4},0,5,2,3,stone);break;
 case 12: for(int i=-6;i<=6;i++){float y=1+cosf(i*.4f);cube(i*1.2f,y/2,0,1.3f,y,2,stone);cube(i*1.2f,y+.35f,1, .6f,.7f,.5f,GRAY);if(i%5==0)cube(i*1.2f,y+1,0,2.5f,2,3,stone);}break;
 case 13: for(int k=0;k<3;k++){float r=5-k*1.2f;DrawCylinder({0,k*2.f,0},r*.7f,r,1.7f,32,MAROON);DrawCylinder({0,k*2.f+1.7f,0},r*.35f,r+.5f,1,32,BLUE);}break;
 case 14: for(int i=-1;i<=1;i++){cube(i*5,1.5f,0,4.5f,3,5,MAROON);DrawCylinder({i*5.0f,3,0},1,3.8f,2,4,GOLD);}break;
 case 15: cube(0,.4f,0,13,.8f,8,BEIGE);for(int i=0;i<5;i++){float x=-4+i*2;DrawSphere({x,2.3f+i*.35f,0},1.8f,RAYWHITE);DrawCylinder({x,.8f,0},0,1.9f,3+i*.5f,12,RAYWHITE);}break;
 case 16: cube(0,2,0,15,.4f,3,GRAY);for(int i=-7;i<=7;i++){float y=2+5*sqrtf(max(0.f,1-i*i/49.f));cube(i,y,0,1.2f,.5f,.5f,DARKGRAY);cube(i,(y+2)/2,0,.15f,y-2+.1f,.15f,GRAY);}for(int x:{-7,7})cube(x,2,0,1.5f,4,4,stone);break;
 case 17: for(int i=-3;i<=3;i++)DrawSphere({i*1.2f,1.1f,0},2.5f+ .3f*cosf(i),Color{185,76,38,255});break;

case 18: cube(0,1,0,4,2,4,stone);cube(0,4,0,2,5,2,GREEN);DrawSphere({0,7,0},.8f,GREEN);cube(1.5f,7,0,.5f,4,.5f,GREEN);DrawSphere({1.5f,9.3f,0},.45f,GOLD); break;
case 19: cube(0,2,0,17,.4f,3,RED);for(int x:{-5,5}){cube(x,5,0,.6f,7,3,RED);cube(x,7,0,2,.4f,3,RED);}for(int i=-8;i<=8;i++){float y=3+4*fabsf(i/8.f);cube(i,y,0,1.1f,.2f,.2f,RED);cube(i,(y+2)/2,0,.08f,y-2,.08f,GRAY);} break;
case 20: cube(0,2,0,15,4,6,GRAY);for(int i=0;i<4;i++){float x=-5+i*3.3f;DrawSphere({x,5,1},1.6f,stone);cube(x,4.8f,2.4f,.5f,.7f,.5f,stone);} break;
case 21: cube(0,4,0,3,8,3,stone);cube(0,7,1.55f,2,2,.15f,WHITE);DrawCylinder({0,8,0},0,2,3,4,DARKBROWN); break;
case 22: for(int x:{-5,5}){cube(x,3,0,3,6,3,stone);DrawCylinder({(float)x,6,0},0,2,2,4,BLUE);}cube(0,2,0,13,.5f,3,GRAY);cube(0,5,0,10,.4f,1,BLUE); break;
case 23: for(int i=0;i<10;i++){float a=i*.6283f;cube(cosf(a)*5,1.5f,sinf(a)*5,1,3,1,GRAY);if(i%2==0)cube(cosf(a+.3f)*5,3.2f,sinf(a+.3f)*5,3,.5f,1,GRAY);} break;
case 24: DrawCylinder({0,0,0},1,8,9,32,GRAY);DrawCylinder({0,6,0},1,3.4f,3,32,RAYWHITE); break;
case 25: for(int i=0;i<4;i++){float w=8-i*1.5f;cube(0,i*1.7f+1,0,w,1.5f,w,WHITE);DrawCylinder({0,i*1.7f+1.7f,0},w*.3f,w*.8f,.8f,4,DARKGREEN);} break;
case 26: for(int i=0;i<8;i++){float w=5-i*.55f;cube(0,i+ .5f,0,w,.8f,w,i%2?WHITE:RED);}DrawCylinder({0,8,0},0,.3f,3,12,RED); break;
case 27: for(int i=0;i<10;i++)cube(0,i+ .5f,0,5-i*.45f,1,4-i*.35f,SKYBLUE);DrawCylinder({0,10,0},0,.3f,3,12,GRAY); break;
case 28: cube(0,4,0,2,8,3,WHITE);for(int i=0;i<8;i++)cube(i*.35f, i+ .5f,0,.5f,1,3,SKYBLUE); break;
case 29: for(int x:{-4,4})cube(x,4,0,1,8,1,GOLD);cube(0,8,0,9,1,1,GOLD);cube(0,.5f,0,9,1,1,GOLD); break;
case 30: cube(0,1,0,4,2,4,stone);cube(0,4,0,1.6f,4,1.3f,WHITE);cube(0,5.5f,0,9,.8f,1,WHITE);DrawSphere({0,6.8f,0},.65f,WHITE); break;
case 31: for(int i=0;i<2;i++)DrawCylinder({i*5.f-2,0,0},1,4,6-i*2,24,GRAY); break;
case 32: for(int i=0;i<32;i++){float a=i*.19635f;cube(cosf(a)*7,1.5f,sinf(a)*5,1.6f,3,1.6f,WHITE);}cube(0,.1f,0,10,.2f,6,GREEN); break;
case 33: cube(0,.3f,0,12,.6f,7,stone);for(int x=-5;x<=5;x+=2)for(int z:{-3,3})DrawCylinder({(float)x,.6f,(float)z},.35f,.45f,4,12,WHITE);cube(0,4.8f,0,12,.5f,7,stone);DrawCylinder({0,5,0},0,7,2,3,stone); break;
case 34: for(int x=-5;x<=5;x+=2)DrawCylinder({(float)x,0,0},.4f,.5f,6,12,stone);cube(0,6.2f,0,12,.4f,1,stone); break;
case 35: for(int i=0;i<7;i++){float x=i*2-6;cube(x,1+i*.4f,0,1.8f,2,2,WHITE);DrawSphere({x,2+i*.4f,0},.8f,BLUE);} break;
case 36: for(int i=0;i<5;i++){float x=i*2.2f-4.4f;cube(x,2,0,1.8f,4,2,RED);DrawSphere({x,4.7f,0},1.1f,i%2?GREEN:BLUE);DrawCylinder({x,5.5f,0},0,.4f,1,12,GOLD);} break;
case 37: cube(0,2,0,12,4,5,MAROON);for(int x:{-5,5}){cube(x,4,0,2,8,2,RED);DrawCylinder({(float)x,8,0},0,1.5f,2,4,GREEN);} break;
case 38: cube(0,2,0,14,4,5,SKYBLUE);for(int i=-6;i<=6;i++){cube(i,2,2.6f,.25f,4,.25f,WHITE);cube(i,2.5f,2.7f,.5f,1,.1f,DARKBLUE);} break;
case 39: DrawCylinder({0,0,0},.4f,1,8,24,GRAY);DrawCylinder({0,6,0},2,2,.8f,32,WHITE);DrawCylinder({0,8,0},0,.2f,3,12,RED); break;
case 40: cube(0,2,0,12,4,5,GRAY);cube(0,4.1f,-2,12,.2f,5,BLUE);for(int i=-5;i<=5;i++)cube(i,2,2.6f,.8f,4,.3f,SKYBLUE);cube(0,.1f,5,14,.2f,5,BLUE); break;
case 41: cube(0,2,0,12,4,4,stone);cube(0,5,0,2,10,3,stone);cube(0,7,1.6f,1.2f,1.2f,.1f,WHITE);DrawCylinder({0,10,0},0,1.5f,2,4,DARKGREEN); break;
case 42: DrawCylinder({0,0,0},1,2,4,16,WHITE);DrawSphere({0,4.5f,0},1.3f,WHITE);DrawSphere({0,4.5f,1},.7f,BEIGE);cube(0,.1f,5,1,.2f,6,SKYBLUE); break;
case 43: for(int x:{-4,0,4})cube(x,4,0,2,8,3,SKYBLUE);cube(0,8.5f,0,14,1,4,WHITE); break;
case 44: for(int i=0;i<5;i++){float x=i*3-6;DrawCylinder({x,0,0},.3f,.7f,5,12,MAROON);DrawCylinder({x,5,0},2,.4f,1,16,PURPLE);DrawSphere({x,6,0},1,GREEN);} break;
case 45: cube(0,2,0,8,4,5,stone);for(int i=0;i<5;i++)DrawCylinder({i*2.f-4,4,0},0,.9f,4+i%2,12,stone); break;
case 46: cube(0,2,0,12,4,7,stone);for(int x:{-5,5})cube(x,4,0,2,8,3,BEIGE);for(int i=-3;i<=3;i++)DrawCylinder({i*1.4f,0,4},.25f,.3f,3,12,WHITE); break;
case 47: for(int i=0;i<12;i++){float a=i*.25f;cube(cosf(a)*7,2,sinf(a)*7,2,4,2,stone);}cube(0,.1f,0,6,.2f,6,BLUE); break;
case 48: cube(0,2,0,8,4,7,stone);DrawSphere({0,4,0},3,GRAY);for(int x:{-5,5})for(int z:{-4,4}){DrawCylinder({(float)x,0,(float)z},.3f,.4f,7,12,stone);DrawCylinder({(float)x,7,(float)z},0,.5f,1.5f,12,GRAY);} break;
case 49: DrawCylinder({0,0,0},2,2.5f,7,24,stone);DrawCylinder({0,7,0},0,2.5f,3,24,GRAY); break;
case 50: for(int i=0;i<7;i++){float x=i*2-6;DrawCylinder({x,0,0},.4f,1.2f,3+i%3,12,stone);DrawSphere({x,3.f+i%3,0},.9f,GRAY);} break;
case 51: for(int i=0;i<7;i++)cube(0,i*.8f+.4f,0,12-i*1.5f,.8f,12-i*1.5f,stone);cube(0,6,0,2,1,2,stone); break;
case 52: cube(0,2,0,10,4,6,WHITE);DrawSphere({0,4,0},2.5f,ORANGE);for(int x:{-4,4})DrawSphere({(float)x,4,0},1,GOLD); break;
case 53: for(int i=0;i<6;i++)cube(-3,i*.8f+.4f,0,8-i, .8f,8-i,stone);for(int i=0;i<4;i++)cube(5,i*.7f+.35f,0,5-i,.7f,5-i,BEIGE); break;
case 54: for(int i=0;i<5;i++){cube(0,i*.7f+.35f,-i,14-i*2,.7f,6,GREEN);for(int j=-2;j<=2;j++)cube(j*2,i*.7f+1,-i,1.5f,1,1.5f,stone);} break;
case 55: cube(0,2,0,8,4,5,stone);for(int x:{-4,4}){cube(x,3,0,2,6,3,stone);DrawSphere({(float)x,6,0},1,GRAY);}cube(0,2,2.6f,1.5f,3,.1f,DARKBROWN); break;
case 56: cube(0,.05f,0,18,.1f,18,BEIGE);for(int i=0;i<12;i++){float a=i*.5236f;cube(cosf(a)*4,.15f,sinf(a)*4,.8f,.1f,.8f,WHITE);}for(int x:{-1,1})for(int i=0;i<6;i++)cube(x*(i+1),.15f,-i,1.4f,.1f,.4f,WHITE); break;
case 57: cube(0,2,0,14,4,7,GRAY);cube(0,4,0,12,.5f,6,GREEN);for(int x:{-6,6})DrawSphere({(float)x,1,0},2,GRAY); break;
case 58: for(int i=0;i<5;i++)cube(0,i*.7f+.35f,-i,10-i*1.5f,.7f,5,GRAY);DrawCylinder({0,3,-4},.5f,.7f,3,12,WHITE);DrawSphere({0,6,-4},.6f,RED); break;
case 59: cube(0,2,0,14,4,5,stone);for(int x:{-6,6}){DrawCylinder({(float)x,0,0},1.5f,1.5f,5,24,stone);DrawSphere({(float)x,5,0},1.5f,GRAY);}for(int i=-4;i<=4;i++)DrawCylinder({(float)i,0,3},.2f,.3f,4,12,WHITE); break;
 }}
void monument(int l){
DrawPlane({
0,-.05f,0}
,{
30,30}
,l==2?BEIGE:GREEN);
Color m={
245,235,215,255}
;
if(l==0){
DrawCube({
0,.3f,0}
,12,.6f,9,m);
DrawCube({
0,2.3f,0}
,6,4,5,m);
DrawSphere({
0,4.8f,0}
,2,m);
DrawCylinder({
0,6.5f,0}
,.05f,.18f,.8f,16,GOLD);
for(int x=-1;
x<=1;
x+=2)for(int z=-1;
z<=1;
z+=2){
DrawCylinder({
x*5.f,.6f,z*3.5f}
,.3f,.45f,5.5f,24,m);
DrawSphere({
x*5.f,6.1f,z*3.5f}
,.45f,m);
}
DrawCube({
0,1.7f,2.53f}
,1.6f,2.7f,.1f,DARKGRAY);
DrawSphere({
0,3,2.53f}
,.8f,DARKGRAY);
for(int i=-1;
i<=1;
i+=2)DrawCube({
i*2.f,2.4f,2.55f}
,.8f,1.4f,.1f,GRAY);
DrawCube({
0,.03f,8}
,2.4f,.06f,6,SKYBLUE);
}
else if(l==1){
DrawCube({
0,.02f,0}
,18,.04f,16,SKYBLUE);
DrawCube({
0,.4f,0}
,9,.8f,8,RAYWHITE);
DrawCube({
0,2,0}
,6,3,5,ORANGE);
DrawCube({
0,4,0}
,5,1.5f,4,GOLD);
DrawSphere({
0,5.1f,0}
,1.5f,GOLD);
for(int x=-1;
x<=1;
x+=2)for(int z=-1;
z<=1;
z+=2)DrawSphere({
x*2.2f,4.7f,z*1.7f}
,.65f,GOLD);
for(int i=-2;
i<=2;
i++){
DrawCube({
i*1.f,2.3f,2.55f}
,.55f,1.4f,.1f,MAROON);
DrawCube({
i*.9f,4,2.05f}
,.45f,.7f,.1f,BROWN);
}
DrawCube({
0,.25f,7}
,2.5f,.5f,7,BEIGE);
}
else if(l==2){
Color pink={
224,119,109,255}
;
for(int f=0;
f<5;
f++){
float w=11-f*1.5f,y=.7f+f*1.4f;
DrawCube({
0,y,0}
,w,1.4f,3,pink);
DrawCube({
0,y+.65f,0}
,w+.2f,.15f,3.2f,BEIGE);
for(int j=0;
j<9-f;
j++){
float x=-w/2+(j+.5f)*w/(9-f);
DrawCube({
x,y,1.55f}
,.55f,.8f,.12f,MAROON);
DrawSphere({
x,y+.4f,1.6f}
,.3f,BEIGE);
}
}
DrawSphere({
0,7,0}
,.65f,pink);
}
else { international(l); }
}
void scenery(int l){

for(int side=-1;
side<=1;
side+=2) for(int i=0;
i<5;
i++){

float x=side*(9.0f+i%2),z=-9.0f+i*4;

DrawCylinder({
x,0,z}
,.15f,.25f,1.7f,10,BROWN);

DrawSphere({
x,2,z}
,.85f,l==2?ORANGE:DARKGREEN);

}

for(int i=-5;
i<=5;
i++){
DrawCube({
i*1.5f,.12f,11}
,1.4f,.24f,.7f,BEIGE);
}

for(int side=-1;
side<=1;
side+=2) for(int i=0;
i<5;
i++){

float x=side*(3.5f+i*.8f);
DrawSphere({
x,.25f,9.5f}
,.22f,i%2?PINK:GOLD);
}

}

void render(RenderTexture2D t,int l,float angle){
Camera3D c={
}
;
c.position={
sinf(angle)*25,12,cosf(angle)*25}
;
c.target={
0,2.8f,0}
;
c.up={
0,1,0}
;
c.fovy=43;
c.projection=CAMERA_PERSPECTIVE;
BeginTextureMode(t);
ClearBackground(SKYBLUE);
BeginMode3D(c);
monument(l);
scenery(l);
EndMode3D();
EndTextureMode();
}

void center(const char*s,int y,int size,Color c){
DrawText(s,(1280-MeasureText(s,size))/2,y,size,c);
}
bool button(Rectangle r,const char*s){
bool h=CheckCollisionPointRec(GetMousePosition(),r);
DrawRectangleRounded(r,.18f,12,h?ORANGE:DARKBLUE);
DrawText(s,r.x+(r.width-MeasureText(s,22))/2,r.y+(r.height-22)/2,22,WHITE);
return h&&IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
void picture(RenderTexture2D t,Rectangle r){
DrawTexturePro(t.texture,{
0,0,600,-600}
,r,{
0,0}
,0,WHITE);
}

void backdrop(){
for(int y=0;
y<850;
y+=5){
float t=y/850.f;
DrawRectangle(0,y,1280,5,{
(unsigned char)(18+20*t),(unsigned char)(26+12*t),(unsigned char)(48+35*t),255}
);
}
for(int i=0;
i<32;
i++){
float x=fmodf(i*137+GetTime()*8,1280);
float y=fmodf(i*83+GetTime()*3,850);
DrawCircle(x,y,2,Fade(GOLD,.25f));
}
}


enum Screen{COUNTRIES,DESTINATIONS,PLAYING,UNLOCKED};
void wrap(const char* s,int x,int y,int width,int font,Color color){string line,word;for(const char* p=s;;p++){if(*p==' '||!*p){string test=line.empty()?word:line+" "+word;if(MeasureText(test.c_str(),font)>width&&!line.empty()){DrawText(line.c_str(),x,y,font,color);y+=font+5;line=word;}else line=test;word.clear();if(!*p)break;}else word+=*p;}DrawText(line.c_str(),x,y,font,color);}
Font bodyFont, headingFont; bool ownBody=false, ownHeading=false;
void loadInfoFonts(){
 bodyFont=GetFontDefault(); headingFont=bodyFont;
 const char* regular="/System/Library/Fonts/Supplemental/Arial.ttf";
 const char* bold="/System/Library/Fonts/Supplemental/Arial Bold.ttf";
 if(FileExists(regular)){Font f=LoadFontEx(regular,48,nullptr,0);if(f.texture.id!=GetFontDefault().texture.id && f.texture.id){bodyFont=f;ownBody=true;}}
 headingFont=bodyFont;
 if(FileExists(bold)){Font f=LoadFontEx(bold,48,nullptr,0);if(f.texture.id!=GetFontDefault().texture.id && f.texture.id){headingFont=f;ownHeading=true;}}
 SetTextureFilter(bodyFont.texture,TEXTURE_FILTER_BILINEAR);
 SetTextureFilter(headingFont.texture,TEXTURE_FILTER_BILINEAR);
}
int infoWrap(const string& str,int x,int y,int width,int size,Color color,bool draw){
 string line,word; for(size_t i=0;i<=str.size();++i){char c=i==str.size()?0:str[i];if(c==' '||!c){string test=line.empty()?word:line+" "+word;if(MeasureTextEx(bodyFont,test.c_str(),size,1).x>width&&!line.empty()){if(draw)DrawTextEx(bodyFont,line.c_str(),{(float)x,(float)y},size,1,color);y+=size+8;line=word;}else line=test;word.clear();}else word+=c;}
 if(draw)DrawTextEx(bodyFont,line.c_str(),{(float)x,(float)y},size,1,color);return y+size+8;
}
int infoSection(const char* title,const string& value,int y,bool draw){
 if(draw)DrawTextEx(headingFont,title,{580.f,(float)y},24,1,Color{135,76,32,255});
 return infoWrap(value,580,y+34,605,23,Color{30,44,65,255},draw)+22;
}
int infoContent(int level,int country,int y,bool draw){
 y=infoSection("LOCATION & GEOGRAPHY",string(places[level].location)+" | "+countries[country]+" | "+continents[country],y,draw);
 y=infoSection("CONSTRUCTION / HISTORICAL PERIOD",profiles[level].date,y,draw);
 y=infoSection("HISTORY",places[level].history,y,draw);
 y=infoSection("ARCHITECTURE & CULTURAL HERITAGE",string(places[level].culture)+" "+heritageDetails[level],y,draw);
 y=infoSection("FAMOUS REGIONAL DISH",string(places[level].food)+". "+dishDetails[level],y,draw);
 y=infoSection("TRADITIONAL REGIONAL DRESS",profiles[level].dress,y,draw);
 y=infoSection("DANCE & MUSIC",profiles[level].dance,y,draw);
 y=infoSection("LOCAL CULTURE & VISITOR EXPERIENCES",profiles[level].experience,y,draw);
 y=infoSection("FUTURE HERITAGE & PRESERVATION",string("Protect the heritage of ")+places[level].name+" through respectful visits, conservation and education. Future generations benefit from preserving its distinctive features and local traditions.",y,draw);
 y=infoSection("DID YOU KNOW?",places[level].fact,y,draw);
 y=infoSection("COUNTRY PROFILE",string("Capital: ")+capitals[country]+" | Language: "+languages[country]+" | Currency: "+currencies[country]+" | Celebration: "+festivals[country],y,draw);
 return y;
}
int main(){InitWindow(1280,850,"Virasat of World");SetTargetFPS(60);loadInfoFonts();float scroll=0;Screen screen=COUNTRIES;Puzzle p;int page=0,country=0,level=0,rendered=-1;bool visited[60]={};TravelHistory<int> history; vector<Result> results; queue<int> itinerary; string saveError; string search; try{loadProgress(visited);}catch(const exception& e){saveError=e.what();}float timer=0,angle=0;auto image=LoadRenderTexture(600,600),preview=LoadRenderTexture(600,600);while(!WindowShouldClose()){
if((screen==PLAYING||screen==UNLOCKED)&&rendered!=level){render(image,level,0);rendered=level;}
if(screen==PLAYING){timer+=GetFrameTime();angle+=GetFrameTime()*.35f;render(preview,level,angle);}
BeginDrawing();ClearBackground(DARKBLUE);backdrop();int count=0;for(bool v:visited)count+=v;
if(screen==COUNTRIES){int ch=GetCharPressed();while(ch>0){if(ch>=32&&ch<=126&&search.size()<30)search+=char(ch);ch=GetCharPressed();}if(IsKeyPressed(KEY_BACKSPACE)&&!search.empty())search.pop_back();if(!search.empty()){for(int i=0;i<20;i++)if(string(countries[i]).find(search)!=string::npos){page=i/10;break;}}DrawText(TextFormat("Search (case sensitive): %s",search.c_str()),65,195,18,GOLD);center("VIRASAT OF WORLD",35,65,GOLD);center("REBUILD HISTORY. DISCOVER CULTURES.",110,32,WHITE);center("Choose a country | India or international destinations",165,24,SKYBLUE);for(int k=0;k<10;k++){int i=page*10+k;float x=65+(k%2)*600,y=225+(k/2)*92;int done=0;for(int j=0;j<3;j++)done+=visited[i*3+j];if(button({x,y,550,55},countries[i])){country=i;screen=DESTINATIONS;}DrawText(TextFormat("%s | %d / 3 discovered",continents[i],done),x+12,y+58,18,WHITE);}if(button({65,710,250,48},"PREVIOUS PAGE"))page=0;if(button({965,710,250,48},"NEXT PAGE"))page=1;center(TextFormat("Page %d / 2 | WORLD PASSPORT: %d / 60",page+1,count),785,25,GOLD);}
else if(screen==DESTINATIONS){center(countries[country],65,60,GOLD);center(TextFormat("%s | Capital: %s",continents[country],capitals[country]),145,25,WHITE);center("Choose a tourist attraction",210,30,SKYBLUE);for(int j=0;j<3;j++){int i=country*3+j;float y=290+j*130;if(button({270,y,740,75},places[i].name)){level=i;HeritageChallenge challenge(j); p.reset(challenge);timer=angle=0;screen=PLAYING;}DrawText(TextFormat("%d x %d blocks | %s",3+j,3+j,visited[i]?"Discovered":"Not yet discovered"),290,y+80,20,GOLD);}if(button({45,745,250,55},"ALL COUNTRIES"))screen=COUNTRIES; if(button({340,745,360,55},"QUEUE UNDISCOVERED")){itinerary=queue<int>();for(int j=0;j<3;j++)if(!visited[country*3+j])itinerary.push(country*3+j);} if(button({740,745,450,55},"PLAY NEXT QUEUED")){if(!itinerary.empty()){level=itinerary.front();itinerary.pop();country=level/3;HeritageChallenge challenge(level%3);p.reset(challenge);timer=angle=0;screen=PLAYING;}}}
else if(screen==PLAYING){DrawText(places[level].name,45,25,38,GOLD);DrawText(TextFormat("%s | %s",countries[country],places[level].location),45,75,22,WHITE);if(button({1000,25,230,55},"DESTINATIONS"))screen=DESTINATIONS;int n=p.size();float t=580.f/n,s=600.f/n;DrawRectangle(35,155,600,600,GOLD);int clicked=-1;for(int i=0;i<n*n;i++){Rectangle d={45+i%n*t+2,165+i/n*t+2,t-4,t-4};int b=p.tile(i);if(!b){DrawRectangleRec(d,DARKGRAY);continue;}int r=(b-1)/n,c=(b-1)%n;DrawTexturePro(image.texture,{c*s,600-(r+1)*s,s,-s},d,{0,0},0,WHITE);DrawRectangleLinesEx(d,2,RAYWHITE);const char* number=TextFormat("%d",b);int font=28;int badgeWidth=MeasureText(number,font)+20;DrawRectangleRounded({d.x+7,d.y+7,(float)badgeWidth,40.0f},0.25f,8,Fade(BLACK,0.85f));DrawText(number,d.x+17,d.y+13,font,WHITE);if(CheckCollisionPointRec(GetMousePosition(),d)&&IsMouseButtonPressed(MOUSE_BUTTON_LEFT))clicked=i;}if(clicked>=0)p.move(clicked);if(IsKeyPressed(KEY_U))p.undo();int z=p.blank();if(IsKeyPressed(KEY_UP)&&z/n>0)p.move(z-n);else if(IsKeyPressed(KEY_DOWN)&&z/n<n-1)p.move(z+n);else if(IsKeyPressed(KEY_LEFT)&&z%n>0)p.move(z-1);else if(IsKeyPressed(KEY_RIGHT)&&z%n<n-1)p.move(z+1);DrawText("LIVE 3D MODEL",700,125,26,GOLD);picture(preview,{700,165,450,450});DrawText(TextFormat("Moves: %d   Time: %ds",p.moves,(int)timer),700,650,25,WHITE);DrawText("Arrange blocks in order. U: undo last move.",45,790,23,WHITE);if(p.solved()){if(!visited[level])history.add(level);visited[level]=true;results.push_back({level,timer});stable_sort(results.begin(),results.end(),[](const Result& a,const Result& b){return a.seconds<b.seconds;});try{saveProgress(visited);saveError.clear();}catch(const exception& e){saveError=e.what();}scroll=0;screen=UNLOCKED;}}
else {center("DESTINATION DISCOVERED!",35,42,GOLD);center(places[level].name,95,34,WHITE);picture(image,{40,180,480,480});DrawRectangleLinesEx({40,180,480,480},3,GOLD);DrawText("WORLD PASSPORT STAMP EARNED",48,685,23,GOLD);DrawText(TextFormat("New discoveries this session: %d",history.size()),48,712,18,WHITE);if(!results.empty())DrawText(TextFormat("Fastest puzzle: %.1fs",results.front().seconds),48,733,16,WHITE);
 DrawRectangleRounded({550,155,690,570},.06f,12,RAYWHITE);
 int total=infoContent(level,country,0,false);float maxScroll=(float)max(0,total-510);
 scroll-=GetMouseWheelMove()*65; if(IsKeyDown(KEY_DOWN))scroll+=GetFrameTime()*260; if(IsKeyDown(KEY_UP))scroll-=GetFrameTime()*260;
 scroll=max(0.f,min(scroll,maxScroll));
 BeginScissorMode(570,180,640,510);infoContent(level,country,180-(int)scroll,true);EndScissorMode();
 DrawRectangle(1217,180,7,510,LIGHTGRAY);float thumb=510.f*510/max(510,total);DrawRectangle(1217,180+(maxScroll>0?scroll/maxScroll*(510-thumb):0),7,thumb,BROWN);
 DrawText("Scroll for more information",580,698,17,DARKBLUE);
 if(button({60,750,340,60},"ALL COUNTRIES"))screen=COUNTRIES;if(button({830,750,340,60},"MORE DESTINATIONS"))screen=DESTINATIONS;}

if(!saveError.empty())DrawText(saveError.c_str(),20,5,16,RED);EndDrawing();}if(ownHeading)UnloadFont(headingFont);if(ownBody)UnloadFont(bodyFont);UnloadRenderTexture(image);UnloadRenderTexture(preview);CloseWindow();}
