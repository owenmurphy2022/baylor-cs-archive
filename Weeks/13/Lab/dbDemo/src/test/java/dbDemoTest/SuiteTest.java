package dbDemoTest;

import org.junit.platform.runner.JUnitPlatform;
import org.junit.platform.suite.api.IncludeClassNamePatterns;
import org.junit.platform.suite.api.SelectPackages;
import org.junit.runner.RunWith;

@RunWith(JUnitPlatform.class)
//@IncludeEngines("junit-jupiter")
@SelectPackages("dbDemoTest")
@IncludeClassNamePatterns({"^.*Tests?$"})
public class SuiteTest {

}
