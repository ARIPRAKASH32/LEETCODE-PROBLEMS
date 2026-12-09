class Solution {
    public boolean matchReplacement(String s, String sub, char[][] mappings) {
        int n=s.length();
        int m=sub.length();
        HashMap<Character,HashSet<Character>> map=new HashMap<>();
        for(char[] ch:mappings){
            map.computeIfAbsent(ch[0],k->new HashSet<>()).add(ch[1]);
        }
        for(int i=0;i<n-m+1;i++){
            for(int j=0;j<m;j++){
                if((s.charAt(i+j)!=sub.charAt(j)) && (!map.containsKey(sub.charAt(j)) || !map.get(sub.charAt(j)).contains(s.charAt(i+j))))
                    break;
                if(j==m-1){
                    return true;
                }
            }
        }
        return false;
    }
}
